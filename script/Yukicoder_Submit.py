import argparse
from getpass import getpass
import json
import os
import re
import sys
from pathlib import Path
from tempfile import NamedTemporaryFile
from urllib.parse import urlsplit

import requests


BASE_URL = "https://yukicoder.me"
API_URL = BASE_URL + "/api/v1"
DATA_DIR = Path(os.environ.get("XDG_DATA_HOME") or Path.home() / ".local/share")
TOKEN_PATH = DATA_DIR / "yukicoder-submit" / "session.json"
LOGIN_HINT = "ユーザーページで API キーを発行し、oj-yukicoder-login で登録してください。"


class CliError(Exception):
    pass


class AuthorizationRequired(CliError):
    pass


def post(path, **kwargs):
    return requests.post(API_URL + path, timeout=10, allow_redirects=False, **kwargs)


def save_token(token):
    TOKEN_PATH.parent.mkdir(mode=0o700, parents=True, exist_ok=True)
    with NamedTemporaryFile("w", dir=TOKEN_PATH.parent, delete=False) as handle:
        staged = Path(handle.name)
        try:
            json.dump({"token": token, "expires_at": None}, handle)
            handle.close()
            staged.replace(TOKEN_PATH)
        finally:
            staged.unlink(missing_ok=True)


def authorization():
    try:
        session = json.loads(TOKEN_PATH.read_text())
        expires_at = session["expires_at"]
        if expires_at is None:
            return {"Authorization": f"Bearer {session['token']}"}
    except (FileNotFoundError, ValueError, TypeError, KeyError):
        pass
    raise AuthorizationRequired(f"yukicoder の API キーの登録が必要です。{LOGIN_HINT}")


def check_response(response):
    if response.status_code == 401:
        raise AuthorizationRequired(f"yukicoder の API キーが無効です。{LOGIN_HINT}")
    if not 200 <= response.status_code < 300:
        raise CliError(f"yukicoder API が HTTP {response.status_code} を返しました。")


def check_authorization(headers):
    response = requests.get(
        API_URL + "/authUser", headers=headers, timeout=10, allow_redirects=False
    )
    check_response(response)


def register_api_key():
    if not sys.stdin.isatty():
        raise CliError("WSL のターミナルから実行してください。")
    key = getpass("yukicoder API キー: ").strip()
    if not key:
        raise CliError("API キーが入力されていません。")
    check_authorization({"Authorization": f"Bearer {key}"})
    save_token(key)
    print("yukicoder の API キーを保存しました。")


def check():
    check_authorization(authorization())
    print("yukicoder の API キーは有効です。")


def submit(url, language, source):
    problem = urlsplit(url)
    path = problem.path.rstrip("/")
    if (problem.scheme, problem.netloc) != ("https", "yukicoder.me") or not re.fullmatch(
        r"/problems/(no/)?[0-9]+", path
    ):
        raise CliError("yukicoder の問題 URL を確認できませんでした。")

    headers = authorization()
    with source.open("rb") as code:
        response = post(path + "/submit", headers=headers, data={"lang": language}, files={"file": code})
    check_response(response)
    submission_id = response.json().get("SubmissionId")
    if not isinstance(submission_id, int) or submission_id <= 0:
        raise CliError("yukicoder の提出 ID を取得できませんでした。")
    print(f"yukicoder 提出完了 {BASE_URL}/submissions/{submission_id}")


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("check")
    commands.add_parser("set-api-key")
    submit_parser = commands.add_parser("submit")
    submit_parser.add_argument("url")
    submit_parser.add_argument("language")
    submit_parser.add_argument("source", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "check":
            check()
        elif args.command == "set-api-key":
            register_api_key()
        else:
            submit(args.url, args.language, args.source)
    except AuthorizationRequired as error:
        print(error, file=sys.stderr)
        return 3
    except CliError as error:
        print(error, file=sys.stderr)
        return 1
    except (requests.RequestException, OSError, ValueError, TypeError, KeyError):
        print("yukicoder の処理を完了できませんでした。", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
