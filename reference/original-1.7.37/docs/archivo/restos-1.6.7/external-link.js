/**
 * Accessible native link overlay for canvas buttons. Real anchors are more
 * interoperable with Webxdc hosts (Delta Chat, ArcaneChat and forks) than
 * assigning window.location or calling window.open from canvas code.
 * Keep activation user-driven; hosts may show their normal link confirmation.
 */
export function createExternalLinkOverlay({
  container,
  target,
  href,
  label,
  getLogicalRect,
  isVisible = () => true,
  documentRef = globalThis.document
}) {
  if (!container || !target || typeof getLogicalRect !== "function") {
    throw new TypeError("External link overlay needs a container, target and getLogicalRect()");
  }
  let parsed;
  try { parsed = new URL(href); } catch { throw new TypeError("External link must be an absolute URL"); }
  if (!["https:", "mailto:"].includes(parsed.protocol)) {
    throw new TypeError("External link must use https: or mailto:");
  }
  const anchor = documentRef.createElement("a");
  anchor.href = href;
  anchor.target = "_blank";
  anchor.rel = "noopener noreferrer";
  anchor.setAttribute("aria-label", label || "Open external link");
  anchor.textContent = label || "Open external link";
  anchor.tabIndex = -1;
  Object.assign(anchor.style, {
    display: "none", position: "absolute", zIndex: "10", opacity: "0.01",
    color: "transparent", background: "transparent", textDecoration: "none",
    touchAction: "manipulation"
  });
  if (!container.style.position || container.style.position === "static") {
    container.style.position = "relative";
  }
  const stopGamePointer = (event) => event.stopPropagation();
  anchor.addEventListener("pointerdown", stopGamePointer);
  anchor.addEventListener("click", stopGamePointer);
  container.appendChild(anchor);

  function update() {
    const logicalRect = isVisible() ? getLogicalRect() : null;
    if (!logicalRect) {
      anchor.style.display = "none";
      anchor.tabIndex = -1;
      return false;
    }
    const targetRect = target.getBoundingClientRect();
    const containerRect = container.getBoundingClientRect();
    const scaleX = targetRect.width / target.width;
    const scaleY = targetRect.height / target.height;
    anchor.style.display = "block";
    anchor.style.left = `${targetRect.left - containerRect.left + logicalRect.x * scaleX}px`;
    anchor.style.top = `${targetRect.top - containerRect.top + logicalRect.y * scaleY}px`;
    anchor.style.width = `${logicalRect.width * scaleX}px`;
    anchor.style.height = `${logicalRect.height * scaleY}px`;
    anchor.tabIndex = 0;
    return true;
  }

  function destroy() {
    anchor.removeEventListener("pointerdown", stopGamePointer);
    anchor.removeEventListener("click", stopGamePointer);
    anchor.remove();
  }

  return { element: anchor, update, destroy };
}
