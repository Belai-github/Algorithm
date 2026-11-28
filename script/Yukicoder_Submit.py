import argparse
import json
import os
import re
import subprocess
import sys
import time
import webbrowser
from pathlib import Path
from tempfile import NamedTemporaryFile
from urllib.parse import urlencode, urlsplit

import requests


BASE_URL = "https://yukicoder.me"
API_URL = BASE_URL + "/api/v1"
DATA_DIR = Path(os.environ.get("XDG_DATA_HOME") or Path.home() / ".local/share")
TOKEN_PATH = DATA_DIR / "yukicoder-submit" / "session.json"
LOGIN_HINT = "oj-yukicoder-login を実行してブラウザで許可してください。"


class CliError(Exception):
    pass


class AuthorizationRequired(CliError):
    pass


def post(path, **kwargs):
    return requests.post(API_URL + path, timeout=10, allow_redirects=False, **kwargs)


def open_browser(url):
    explorer = Path("/mnt/c/Windows/explorer.exe")
    if explorer.is_file():
        subprocess.Popen(
            [str(explorer), url],
            stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
    else:
        webbrowser.open(url)


def save_token(token, expires_in):
    TOKEN_PATH.parent.mkdir(mode=0o700, parents=True, exist_ok=True)
    with NamedTemporaryFile("w", dir=TOKEN_PATH.parent, delete=False) as handle:
        staged = Path(handle.name)
        try:
            json.dump({"token": token, "expires_at": time.time() + expires_in}, handle)
            handle.close()
            staged.replace(TOKEN_PATH)
        finally:
            staged.unlink(missing_ok=True)


def login():
    response = post("/device/code", data={"client_name": "cptest"})
    if response.status_code != 200:
        raise CliError(f"yukicoder の認証を開始できませんでした (HTTP {response.status_code})。")
    code = response.json()
    user_code = code["user_code"]
    url = f"{BASE_URL}/device?{urlencode({'user_code': user_code})}"
    interval = max(1, int(code["interval"]))
    deadline = time.monotonic() + int(code["expires_in"])

    print(f"ブラウザで cptest の提出を許可してください。コード {user_code}", flush=True)
    print(url, flush=True)
    try:
        open_browser(url)
    except OSError:
        pass  # URL はターミナルからも開ける。

    grant = {
        "grant_type": "urn:ietf:params:oauth:grant-type:device_code",
        "device_code": code["device_code"],
    }
    while time.monotonic() + interval < deadline:
        time.sleep(interval)
        response = post("/device/token", data=grant)
        if response.status_code == 200:
            token = response.json()
            save_token(token["access_token"], int(token["expires_in"]))
            print("yukicoder の提出を許可しました。")
            return
        if response.status_code == 400:
            error = response.json().get("error")
            if error == "authorization_pending":
                continue
            if error == "slow_down":
                interval += 5
                continue
            if error == "access_denied":
                raise CliError("yukicoder の提出が拒否されました。")
            if error == "expired_token":
                break
        raise CliError(f"yukicoder の認証を完了できませんでした (HTTP {response.status_code})。")
    raise CliError(f"yukicoder の認証が時間切れになりました。{LOGIN_HINT}")


def authorization():
    try:
        session = json.loads(TOKEN_PATH.read_text())
        if time.time() < session["expires_at"]:
            return {"Authorization": f"Bearer {session['token']}"}
    except (FileNotFoundError, ValueError, TypeError, KeyError):
        pass
    raise AuthorizationRequired(f"yukicoder の提出許可が必要です。{LOGIN_HINT}")


def check_response(response):
    if response.status_code == 401:
        raise AuthorizationRequired(f"yukicoder の提出許可が失効しています。{LOGIN_HINT}")
    if not 200 <= response.status_code < 300:
        raise CliError(f"yukicoder API が HTTP {response.status_code} を返しました。")


def check():
    response = requests.get(
        API_URL + "/authUser", headers=authorization(), timeout=10, allow_redirects=False
    )
    check_response(response)
    print("yukicoder の提出許可は有効です。")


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
    commands.add_parser("login")
    commands.add_parser("check")
    submit_parser = commands.add_parser("submit")
    submit_parser.add_argument("url")
    submit_parser.add_argument("language")
    submit_parser.add_argument("source", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "login":
            login()
        elif args.command == "check":
            check()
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
