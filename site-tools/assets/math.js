// Arithmatex normalizes both Markdown delimiter styles to \( \) and \[ \].
// Restrict MathJax to those elements so code examples remain literal.
window.MathJax = {
  tex: {
    inlineMath: [["\\(", "\\)"]],
    displayMath: [["\\[", "\\]"]],
    processEscapes: true
  },
  options: {
    ignoreHtmlClass: ".*|",
    processHtmlClass: "arithmatex"
  },
  chtml: {
    matchFontHeight: true
  }
};
