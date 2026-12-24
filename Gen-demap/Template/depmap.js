/* global PROJECT_TITLE, PROJECT_SUBTITLE, NODES_DATA, EDGES_DATA, COLORS, INIT_POS */

const NODE_W = 200;
const NODE_H = 42;
const NODE_GAP = 30;
const GRID_X = NODE_W + NODE_GAP;
const GRID_Y = NODE_H + NODE_GAP;

const SVG_ICONS = {
	link: `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M9 15l6 -6"/><path d="M11 6l.463 -.536a5 5 0 0 1 7.071 7.072l-.534 .464"/><path d="M13 18l-.397 .534a5.068 5.068 0 0 1 -7.127 0a4.972 4.972 0 0 1 0 -7.071l.524 -.463"/></svg>`,
	search: `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M3 10a7 7 0 1 0 14 0a7 7 0 1 0 -14 0"/><path d="M21 21l-6 -6"/></svg>`,
	rotate: `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M19.95 11a8 8 0 1 0 -.5 4m.5 5v-5h-5"/></svg>`,
	x: `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M18 6l-12 12"/><path d="M6 6l12 12"/></svg>`,
	warn: `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M12 9v4"/><path d="M10.363 3.591l-8.106 13.534a1.914 1.914 0 0 0 1.636 2.871h16.214a1.914 1.914 0 0 0 1.636 -2.87l-8.106 -13.536a1.914 1.914 0 0 0 -3.274 0"/><path d="M12 16h.01"/></svg>`,
	"arrow-left": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12l14 0"/><path d="M5 12l4 4"/><path d="M5 12l4 -4"/></svg>`,
	"arrow-right": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12l14 0"/><path d="M15 16l4 -4"/><path d="M15 8l4 4"/></svg>`,
	"corner-down-right": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M6 6v6a3 3 0 0 0 3 3h10l-4 -4m0 8l4 -4"/></svg>`,
	"corner-right-up": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M6 18h6a3 3 0 0 0 3 -3v-10l-4 4m8 0l-4 -4"/></svg>`,
	"big-right": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M4 9h8v-3.586a1 1 0 0 1 1.707 -.707l6.586 6.586a1 1 0 0 1 0 1.414l-6.586 6.586a1 1 0 0 1 -1.707 -.707v-3.586h-8a1 1 0 0 1 -1 -1v-4a1 1 0 0 1 1 -1"/></svg>`,
	"big-left": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M20 15h-8v3.586a1 1 0 0 1 -1.707 .707l-6.586 -6.586a1 1 0 0 1 0 -1.414l6.586 -6.586a1 1 0 0 1 1.707 .707v3.586h8a1 1 0 0 1 1 1v4a1 1 0 0 1 -1 1"/></svg>`,
	"big-down": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M15 4v8h3.586a1 1 0 0 1 .707 1.707l-6.586 6.586a1 1 0 0 1 -1.414 0l-6.586 -6.586a1 1 0 0 1 .707 -1.707h3.586v-8a1 1 0 0 1 1 -1h4a1 1 0 0 1 1 1"/></svg>`,
	"big-up": `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><path d="M9 20v-8h-3.586a1 1 0 0 1 -.707 -1.707l6.586 -6.586a1 1 0 0 1 1.414 0l6.586 6.586a1 1 0 0 1 -.707 1.707h-3.586v8a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1"/></svg>`,
};

// État global
let scale = 0.48;
let tx = 60;
let ty = 40;
let dragging = false;
let lastMX = 0;
let lastMY = 0;
let selectedNode = null;
let highlightNodes = new Set();
let searchQuery = "";
let multiSel = [];
let dragState = null;
let resizeRaf = null;

const hiddenEdgeNodes = new Set();
const activeEdgeTypes = new Set(["include", "call", "calls_h", "implements", "h_includes_h"]);

const container = document.getElementById("canvas-container");
const canvas = document.getElementById("cv");
const ctx = canvas.getContext("2d");
const tooltip = document.getElementById("tooltip");
const sidePanel = document.getElementById("side-panel");
const spTitle = document.getElementById("sp-title");
const spMeta = document.getElementById("sp-meta");
const spBody = document.getElementById("sp-body");

// Indexation des modules, positions et liens
const groups = {};
for (const [f, n] of Object.entries(NODES_DATA)) {
	(groups[n.group] ??= []).push(f);
}
for (const g of Object.keys(groups)) {
	groups[g].sort((a, b) => {
		const aH = a.endsWith(".h") ? 0 : 1;
		const bH = b.endsWith(".h") ? 0 : 1;
		return aH !== bH ? aH - bH : a.localeCompare(b);
	});
}

const positions = Object.fromEntries(
	Object.entries(INIT_POS).map(([f, p]) => [f, { x: p.x, y: p.y }])
);

const groupOffsets = Object.fromEntries(
	Object.keys(groups).map((g) => [g, { dx: 0, dy: 0 }])
);

const nodeEdges = Object.fromEntries(
	Object.keys(NODES_DATA).map((f) => [f, { out: [], in: [] }])
);
for (const e of EDGES_DATA) {
	nodeEdges[e.src]?.out.push(e);
	nodeEdges[e.tgt]?.in.push(e);
}

const orphanFiles = new Set(
	Object.keys(NODES_DATA).filter(
		(f) => !(nodeEdges[f]?.out.length || nodeEdges[f]?.in.length)
	)
);

// Utilitaires
function hydrateIcons(root = document) {
	root.querySelectorAll(".ico[data-ico]").forEach((el) => {
		const svg = SVG_ICONS[el.dataset.ico];
		if (svg) el.innerHTML = svg;
	});
}

function escapeHtml(str) {
	return String(str).replace(/[&<>"']/g, (ch) => ({
		"&": "&amp;",
		"<": "&lt;",
		">": "&gt;",
		'"': "&quot;",
		"'": "&#39;",
	}[ch]));
}

function truncateLabel(text, maxChars = 22) {
	return text.length > maxChars ? `${text.slice(0, maxChars - 1)}...` : text;
}

function hashStr(s) {
	let h = 0;
	for (let i = 0; i < s.length; i++) h = ((h << 5) - h + s.charCodeAt(i)) | 0;
	return h;
}

function screenToWorld(sx, sy) {
	return [(sx - tx) / scale, (sy - ty) / scale];
}

function getGroupColors(g) {
	return COLORS[g] || COLORS.other || { bg: "#f5f5f5", border: "#aaaaaa", text: "#444444" };
}

function nodePos(fname) {
	const base = positions[fname];
	const g = NODES_DATA[fname]?.group;
	const off = groupOffsets[g] || { dx: 0, dy: 0 };
	return { x: base.x + off.dx, y: base.y + off.dy };
}

function getGroupBounds(gname) {
	let x1 = Infinity, y1 = Infinity, x2 = -Infinity, y2 = -Infinity;
	for (const f of groups[gname] || []) {
		const p = nodePos(f);
		x1 = Math.min(x1, p.x - 10);
		y1 = Math.min(y1, p.y - 26);
		x2 = Math.max(x2, p.x + NODE_W + 10);
		y2 = Math.max(y2, p.y + NODE_H + 10);
	}
	return { x1, y1, x2, y2 };
}

// Sélection & alignement
function updateAlignBar() {
	const bar = document.getElementById("align-bar");
	document.getElementById("ab-count").textContent = String(multiSel.length);
	bar.classList.toggle("visible", multiSel.length >= 2);
}

function clearMultiSel() {
	multiSel = [];
	updateAlignBar();
	draw();
}

function selectNode(fname) {
	selectedNode = fname;
	highlightNodes.clear();
	multiSel = [];
	updateAlignBar();

	if (!fname) {
		closeSidePanel();
		return;
	}
	for (const edge of EDGES_DATA) {
		if (edge.src === fname) highlightNodes.add(edge.tgt);
		if (edge.tgt === fname) highlightNodes.add(edge.src);
	}
	renderSidePanel(fname);
	draw();
}

function toggleMultiSel(fname) {
	if (selectedNode && multiSel.length === 0) {
		multiSel = [selectedNode];
	}
	selectedNode = null;
	highlightNodes.clear();
	closeSidePanel();

	const idx = multiSel.indexOf(fname);
	if (idx === -1) multiSel.push(fname);
	else multiSel.splice(idx, 1);
	updateAlignBar();
	draw();
}

function resolveGroupOverlaps(g, pinnedFile) {
	const files = groups[g] || [];
	if (files.length < 2) return;
	for (let pass = 0; pass < 20; pass++) {
		let moved = false;
		for (let i = 0; i < files.length; i++) {
			for (let j = i + 1; j < files.length; j++) {
				const fa = files[i], fb = files[j];
				const pa = positions[fa], pb = positions[fb];
				const ox = GRID_X - Math.abs(pb.x - pa.x);
				const oy = GRID_Y - Math.abs(pb.y - pa.y);
				if (ox <= 0 || oy <= 0) continue;
				const aPin = fa === pinnedFile;
				const bPin = fb === pinnedFile;
				if (ox < oy) {
					const dir = pb.x - pa.x >= 0 ? 1 : -1;
					if (aPin) pb.x = pa.x + dir * GRID_X;
					else if (bPin) pa.x = pb.x - dir * GRID_X;
					else pb.x = pa.x + dir * GRID_X;
				} else {
					const dir = pb.y - pa.y >= 0 ? 1 : -1;
					if (aPin) pb.y = pa.y + dir * GRID_Y;
					else if (bPin) pa.y = pb.y - dir * GRID_Y;
					else pb.y = pa.y + dir * GRID_Y;
				}
				moved = true;
			}
		}
		if (!moved) break;
	}
}

function lineUp(dir) {
	if (multiSel.length < 2) return;
	const anchor = nodePos(multiSel[0]);
	const stepX = dir === "right" ? GRID_X : dir === "left" ? -GRID_X : 0;
	const stepY = dir === "down" ? GRID_Y : dir === "up" ? -GRID_Y : 0;

	multiSel.forEach((f, i) => {
		const g = NODES_DATA[f]?.group;
		const off = groupOffsets[g] || { dx: 0, dy: 0 };
		positions[f].x = anchor.x + i * stepX - off.dx;
		positions[f].y = anchor.y + i * stepY - off.dy;
	});
	for (const f of multiSel) {
		const g = NODES_DATA[f]?.group;
		if (g) resolveGroupOverlaps(g, f);
	}
	draw();
}

// Panneau latéral
function renderSidePanel(fname) {
	const n = NODES_DATA[fname];
	if (!n) return;
	const eout = nodeEdges[fname]?.out || [];
	const ein = nodeEdges[fname]?.in || [];
	const statics = n.static_funcs || [];

	spTitle.textContent = fname;
	spMeta.textContent = `Module: ${n.group} · ${n.funcs.length} fonctions · ${statics.length} static · ${n.is_header ? "Header .h" : "Source .c"}`;

	if (hiddenEdgeNodes.has(fname)) {
		spMeta.innerHTML += `<br><span class="hidden-badge"><span class="ico" data-ico="x"></span> Liens masqués · Shift+Clic pour réafficher</span>`;
	}
	if (orphanFiles.has(fname)) {
		spMeta.innerHTML += `<br><span class="sp-warn"><span class="ico" data-ico="warn"></span> Orphelin — aucun lien détecté</span>`;
	}

	const section = (title, edges, sideKey) => {
		let h = `<div class="sp-section"><h4>${title} <span class="cnt">${edges.length}</span></h4>`;
		if (!edges.length) return `${h}<div class="sp-empty">Aucun</div></div>`;
		for (const e of edges) {
			const other = sideKey === "src" ? e.src : e.tgt;
			const tags = (e.fns || []).map((fn) => `<span class="fn-tag">${escapeHtml(fn)}</span>`).join("");
			h += `<div class="sp-row" onclick="selectNode('${escapeHtml(other).replace(/'/g, "\\'")}')">`
				+ `<div class="sp-file">${escapeHtml(other)}</div>`
				+ (tags ? `<div class="sp-fns">${tags}</div>` : "")
				+ `</div>`;
		}
		return `${h}</div>`;
	};

	const staticHtml = statics.length
		? `<div class="sp-statics">${statics.map((fn) => `<span class="fn-tag static-fn">${escapeHtml(fn)}</span>`).join("")}</div>`
		: `<div class="sp-empty">Aucune</div>`;

	spBody.innerHTML =
		`<div class="sp-section"><h4>Static (fichier) <span class="cnt">${statics.length}</span></h4>${staticHtml}</div>`
		+ section('<span class="ico" data-ico="arrow-left"></span> Appelé par', ein.filter((e) => e.type === "call" || e.type === "calls_h"), "src")
		+ section('<span class="ico" data-ico="arrow-right"></span> Appelle', eout.filter((e) => e.type === "call" || e.type === "calls_h"), "tgt")
		+ section('<span class="ico" data-ico="corner-down-right"></span> Inclut', eout.filter((e) => e.type === "include" || e.type === "h_includes_h"), "tgt")
		+ section('<span class="ico" data-ico="corner-right-up"></span> Inclus par', ein.filter((e) => e.type === "include" || e.type === "h_includes_h"), "src");

	hydrateIcons(spBody);
	hydrateIcons(sidePanel.querySelector(".sp-head"));

	sidePanel.classList.add("open");
	container.classList.add("panel-open");
	updatePanelTop();
	scheduleResize();
}

function closeSidePanel() {
	sidePanel.classList.remove("open");
	container.classList.remove("panel-open");
	selectedNode = null;
	highlightNodes.clear();
	scheduleResize();
}

function updatePanelTop() {
	const controls = document.getElementById("controls");
	sidePanel.style.top = `${controls ? controls.getBoundingClientRect().bottom : 0}px`;
}

// Rendu Canvas
function scheduleResize() {
	if (resizeRaf) cancelAnimationFrame(resizeRaf);
	resizeRaf = requestAnimationFrame(() => {
		resizeRaf = null;
		resize();
	});
}

function resize() {
	const dpr = window.devicePixelRatio || 1;
	const w = Math.max(1, Math.floor(container.clientWidth));
	const h = Math.max(1, Math.floor(container.clientHeight));

	canvas.width = Math.max(1, Math.floor(w * dpr));
	canvas.height = Math.max(1, Math.floor(h * dpr));
	canvas.style.width = `${w}px`;
	canvas.style.height = `${h}px`;

	ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
	updatePanelTop();
	draw();
}

function roundRect(x, y, w, h, r) {
	ctx.beginPath();
	ctx.moveTo(x + r, y);
	ctx.arcTo(x + w, y, x + w, y + h, r);
	ctx.arcTo(x + w, y + h, x, y + h, r);
	ctx.arcTo(x, y + h, x, y, r);
	ctx.arcTo(x, y, x + w, y, r);
	ctx.closePath();
}

function rectBorderPoint(cx, cy, w, h, dirx, diry) {
	if (!dirx && !diry) return { x: cx, y: cy };
	const k = Math.min(
		dirx ? (w / 2) / Math.abs(dirx) : Infinity,
		diry ? (h / 2) / Math.abs(diry) : Infinity
	);
	return { x: cx + dirx * k, y: cy + diry * k };
}

function edgePts(e) {
	if (!NODES_DATA[e.src] || !NODES_DATA[e.tgt]) return null;
	const sp = nodePos(e.src);
	const tp = nodePos(e.tgt);
	const sx = sp.x + NODE_W / 2, sy = sp.y + NODE_H / 2;
	const tx2 = tp.x + NODE_W / 2, ty2 = tp.y + NODE_H / 2;
	const dx = tx2 - sx, dy = ty2 - sy;
	const len = Math.hypot(dx, dy) || 1;
	const ux = dx / len, uy = dy / len;
	const p1 = rectBorderPoint(sx, sy, NODE_W + 4, NODE_H + 4, ux, uy);
	const p2 = rectBorderPoint(tx2, ty2, NODE_W + 4, NODE_H + 4, -ux, -uy);
	const offs = Math.min(6, Math.max(0, Math.hypot(p2.x - p1.x, p2.y - p1.y) / 2 - 1));
	return { x1: p1.x + ux * offs, y1: p1.y + uy * offs, x2: p2.x - ux * offs, y2: p2.y - uy * offs };
}

function edgeStyle(e) {
	switch (e.type) {
		case "call": return { color: "#ffcc55", w: 1.4 + Math.min(e.count * 0.15, 2) };
		case "include": return { color: "#6699ff", w: 1.1 };
		case "calls_h": return { color: "#ff88aa", w: 1.5 };
		case "implements": return { color: "#44ee99", w: 1.8 };
		case "h_includes_h": return { color: "#bb99ff", w: 1.1 };
		default: return { color: "#888888", w: 0.9 };
	}
}

function drawArrow(x1, y1, x2, y2, color, width, dashed, alpha, bowSeed) {
	const dx = x2 - x1, dy = y2 - y1, len = Math.hypot(dx, dy);
	if (len < 2 || alpha < 0.01) return;

	const bow = len > 90 ? bowSeed * Math.min(1, (len - 90) / 130) : 0;
	const cx = (x1 + x2) / 2 - (dy / len) * bow;
	const cy = (y1 + y2) / 2 + (dx / len) * bow;
	const ang = bow === 0 ? Math.atan2(dy, dx) : Math.atan2(2 * (cy - y1) + 2 * (y2 - cy), 2 * (cx - x1) + 2 * (x2 - cx));
	const as = 7 + Math.min(width, 2.5) * 1.4;
	const lx = x2 - as * Math.cos(0.42) * Math.cos(ang);
	const ly = y2 - as * Math.cos(0.42) * Math.sin(ang);

	ctx.save();
	ctx.globalAlpha = alpha;
	ctx.strokeStyle = color;
	ctx.lineWidth = width;
	ctx.lineCap = "round";
	ctx.setLineDash(dashed ? [5, 3] : []);
	ctx.beginPath();
	ctx.moveTo(x1, y1);
	if (bow === 0) ctx.lineTo(lx, ly);
	else ctx.quadraticCurveTo(cx, cy, lx, ly);
	ctx.stroke();

	ctx.fillStyle = color;
	ctx.setLineDash([]);
	ctx.beginPath();
	ctx.moveTo(x2, y2);
	ctx.lineTo(x2 - as * Math.cos(ang - 0.42), y2 - as * Math.sin(ang - 0.42));
	ctx.lineTo(x2 - as * Math.cos(ang + 0.42), y2 - as * Math.sin(ang + 0.42));
	ctx.closePath();
	ctx.fill();
	ctx.restore();
}

function draw() {
	const W = container.clientWidth;
	const H = container.clientHeight;

	// Efface tout le buffer physique avant toute transformation pour éviter les traînées
	ctx.save();
	ctx.setTransform(1, 0, 0, 1, 0, 0);
	ctx.clearRect(0, 0, canvas.width, canvas.height);
	ctx.restore();

	ctx.fillStyle = "#080812";
	ctx.fillRect(0, 0, W, H);

	if (scale > 0.2) {
		ctx.strokeStyle = "#101028";
		ctx.lineWidth = 0.5;
		const gs = 100 * scale;
		for (let x = tx % gs; x < W; x += gs) { ctx.beginPath(); ctx.moveTo(x, 0); ctx.lineTo(x, H); ctx.stroke(); }
		for (let y = ty % gs; y < H; y += gs) { ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(W, y); ctx.stroke(); }
	}

	ctx.save();
	ctx.translate(tx, ty);
	ctx.scale(scale, scale);

	for (const gname of Object.keys(groups)) {
		const b = getGroupBounds(gname);
		const c = getGroupColors(gname);
		ctx.save();
		ctx.globalAlpha = 0.06;
		ctx.fillStyle = c.bg;
		roundRect(b.x1, b.y1, b.x2 - b.x1, b.y2 - b.y1, 14);
		ctx.fill();
		ctx.globalAlpha = 0.45;
		ctx.strokeStyle = c.border;
		ctx.lineWidth = 1.5;
		ctx.setLineDash([5, 4]);
		roundRect(b.x1, b.y1, b.x2 - b.x1, b.y2 - b.y1, 14);
		ctx.stroke();
		ctx.setLineDash([]);
		ctx.globalAlpha = 0.9;
		ctx.fillStyle = c.border;
		ctx.font = "bold 12px Segoe UI, sans-serif";
		ctx.fillText(`Module ${gname}`, b.x1 + 12, b.y1 + 16);
		ctx.restore();
	}

	for (const e of EDGES_DATA) {
		if (!activeEdgeTypes.has(e.type)) continue;
		if (hiddenEdgeNodes.has(e.src) || hiddenEdgeNodes.has(e.tgt)) continue;
		const pts = edgePts(e);
		if (!pts) continue;
		const st = edgeStyle(e);
		const sameGroup = NODES_DATA[e.src]?.group === NODES_DATA[e.tgt]?.group;
		const connected = selectedNode && (e.src === selectedNode || e.tgt === selectedNode);
		const alpha = selectedNode ? (connected ? 1 : 0) : (multiSel.length ? 0 : (sameGroup ? 0.2 : 0.35));
		const bowSeed = 8 + (Math.abs(hashStr(`${e.src}>${e.tgt}${e.type}`)) % 13);
		drawArrow(pts.x1, pts.y1, pts.x2, pts.y2, st.color, st.w, !connected, alpha, bowSeed);
	}

	const allNodes = Object.keys(NODES_DATA).sort((a, b) => (a.endsWith(".h") ? 1 : 0) - (b.endsWith(".h") ? 1 : 0));
	for (const fname of allNodes) {
		const n = NODES_DATA[fname];
		const p = nodePos(fname);
		const c = getGroupColors(n.group);
		const isSel = fname === selectedNode;
		const isHi = highlightNodes.has(fname) || isSel;
		const isSrch = searchQuery && fname.toLowerCase().includes(searchQuery.toLowerCase());
		const multiIdx = multiSel.indexOf(fname);
		const isMulti = multiIdx !== -1;
		const isHidden = hiddenEdgeNodes.has(fname);
		const dimmed = (selectedNode && !isHi && !isMulti) || (multiSel.length > 0 && !isMulti);

		ctx.save();
		ctx.globalAlpha = dimmed ? 0.12 : 1;
		roundRect(p.x, p.y, NODE_W, NODE_H, 7);
		ctx.fillStyle = isMulti ? "#0e2242" : isSel ? "#141c44" : isHidden ? "#240c18" : isSrch ? "#261c00" : "#101026";
		ctx.fill();
		ctx.strokeStyle = isMulti ? "#66bbff" : isSrch ? "#ffdd44" : isSel ? "#8ec5ff" : isHidden ? "#e04878" : orphanFiles.has(fname) ? "#c44b4b" : c.border;
		ctx.lineWidth = isMulti || isSel || isSrch || isHidden ? 2 : 1;
		ctx.stroke();

		ctx.fillStyle = isHidden ? "#e04878" : c.border;
		ctx.fillRect(p.x, p.y + 4, fname.endsWith(".h") ? 4 : 3, NODE_H - 8);

		ctx.font = `${isSel || isHidden ? "bold " : ""}${fname.endsWith(".h") ? "italic " : ""}10.5px "Cascadia Code", "Fira Code", monospace`;
		ctx.fillStyle = isSrch ? "#ffdd44" : isSel ? "#eef6ff" : isHidden ? "#ffa0be" : "#cbd6ec";
		ctx.textBaseline = "middle";
		ctx.fillText(truncateLabel(fname), p.x + 16, p.y + NODE_H / 2);

		if (isMulti) {
			ctx.fillStyle = "#5cb6ff";
			ctx.beginPath();
			ctx.arc(p.x + 10, p.y - 4, 9, 0, Math.PI * 2);
			ctx.fill();
			ctx.fillStyle = "#061529";
			ctx.font = "bold 8px sans-serif";
			ctx.textAlign = "center";
			ctx.fillText(String(multiIdx + 1), p.x + 10, p.y - 3.5);
		}
		ctx.restore();
	}
	ctx.restore();

	const statsEl = document.getElementById("stats");
	if (statsEl) {
		statsEl.textContent = `${allNodes.length} fichiers · ${EDGES_DATA.length} liens · ${Math.round(scale * 100)}%`;
	}
}

// Interactions
function getNodeAt(sx, sy) {
	const [wx, wy] = screenToWorld(sx, sy);
	const files = Object.keys(NODES_DATA).reverse();
	for (const f of files) {
		const p = nodePos(f);
		if (wx >= p.x && wx <= p.x + NODE_W && wy >= p.y && wy <= p.y + NODE_H) return f;
	}
	return null;
}

function getGroupAt(sx, sy) {
	const [wx, wy] = screenToWorld(sx, sy);
	for (const gname of Object.keys(groups)) {
		const b = getGroupBounds(gname);
		if (wx >= b.x1 && wx <= b.x2 && wy >= b.y1 && wy <= b.y1 + 22) return gname;
	}
	return null;
}

function toggleEdgeType(t) {
	if (activeEdgeTypes.has(t)) activeEdgeTypes.delete(t);
	else activeEdgeTypes.add(t);
	document.querySelector(`.el[data-etype="${t}"]`)?.classList.toggle("active", activeEdgeTypes.has(t));
	draw();
}

function updateHover(e) {
	const rect = container.getBoundingClientRect();
	const sx = e.clientX - rect.left, sy = e.clientY - rect.top;
	const fname = sx >= 0 && sy >= 0 && sx <= rect.width && sy <= rect.height ? getNodeAt(sx, sy) : null;
	if (!fname) {
		tooltip.style.display = "none";
		return;
	}
	const n = NODES_DATA[fname];
	const statics = n.static_funcs || [];
	let html = `<strong>${escapeHtml(fname)}</strong>`
		+ `<div class="meta">Module: ${escapeHtml(n.group)} · ${n.funcs.length} fonctions · ${statics.length} static</div>`;
	if (n.funcs.length) {
		html += `<div class="fn-list">${n.funcs.slice(0, 14).map((fn) => `<span class="fn-tag">${escapeHtml(fn)}</span>`).join("")}`
			+ `${n.funcs.length > 14 ? ` <span class="meta">+${n.funcs.length - 14}</span>` : ""}</div>`;
	}
	html += `<div class="meta" style="margin-top:6px;">Clic: détails · Shift+Clic sélectionné: masquer liens</div>`;
	tooltip.innerHTML = html;
	tooltip.style.display = "block";
	const lx = Math.min(window.innerWidth - tooltip.offsetWidth - 10, Math.max(10, e.clientX + 16));
	const ly = Math.min(window.innerHeight - tooltip.offsetHeight - 10, Math.max(10, e.clientY + 10));
	tooltip.style.left = `${lx}px`;
	tooltip.style.top = `${ly}px`;
}

container.addEventListener("wheel", (e) => {
	e.preventDefault();
	const rect = container.getBoundingClientRect();
	const mx = e.clientX - rect.left, my = e.clientY - rect.top;
	const factor = e.deltaY < 0 ? 1.12 : 0.88;
	tx = mx - (mx - tx) * factor;
	ty = my - (my - ty) * factor;
	scale = Math.max(0.08, Math.min(5, scale * factor));
	draw();
}, { passive: false });

container.addEventListener("mousedown", (e) => {
	const rect = container.getBoundingClientRect();
	const sx = e.clientX - rect.left, sy = e.clientY - rect.top;
	lastMX = e.clientX;
	lastMY = e.clientY;
	dragging = false;

	const fname = getNodeAt(sx, sy);
	const gname = fname ? null : getGroupAt(sx, sy);

	if (e.shiftKey) {
		dragState = { type: "shift_sel", fname };
	} else if (fname) {
		dragState = { type: "node_drag", name: fname, originX: positions[fname].x, originY: positions[fname].y };
		canvas.classList.add("grabbing");
	} else if (gname) {
		dragState = { type: "group", name: gname };
		canvas.classList.add("grab-group");
	} else {
		dragState = { type: "pan" };
		canvas.classList.add("grabbing");
	}
});

window.addEventListener("mousemove", (e) => {
	if (!dragState) return;
	const dx = e.clientX - lastMX, dy = e.clientY - lastMY;
	if (Math.abs(dx) + Math.abs(dy) > 3) dragging = true;

	if (dragState.type === "node_drag") {
		const rect = container.getBoundingClientRect();
		const [wx, wy] = screenToWorld(e.clientX - rect.left, e.clientY - rect.top);
		const g = NODES_DATA[dragState.name]?.group;
		const off = groupOffsets[g] || { dx: 0, dy: 0 };
		positions[dragState.name].x = wx - NODE_W / 2 - off.dx;
		positions[dragState.name].y = wy - NODE_H / 2 - off.dy;
	} else if (dragState.type === "pan") {
		tx += dx;
		ty += dy;
	} else if (dragState.type === "group" && dragging) {
		groupOffsets[dragState.name].dx += dx / scale;
		groupOffsets[dragState.name].dy += dy / scale;
	}
	lastMX = e.clientX;
	lastMY = e.clientY;
	draw();
	updateHover(e);
});

window.addEventListener("mouseup", (e) => {
	if (!dragState) return;
	const rect = container.getBoundingClientRect();
	const sx = e.clientX - rect.left, sy = e.clientY - rect.top;
	const fname = getNodeAt(sx, sy);

	if (dragState.type === "node_drag") {
		const name = dragState.name;
		if (dragging) {
			const g = NODES_DATA[name]?.group;
			if (g) resolveGroupOverlaps(g, name);
		} else {
			selectNode(name === selectedNode ? null : name);
		}
	} else if (dragState.type === "shift_sel" && !dragging && fname) {
		if (fname === selectedNode) {
			if (hiddenEdgeNodes.has(fname)) hiddenEdgeNodes.delete(fname);
			else hiddenEdgeNodes.add(fname);
			renderSidePanel(fname);
			draw();
		} else {
			toggleMultiSel(fname);
		}
	} else if (!dragging && dragState.type === "pan") {
		selectNode(null);
	}

	canvas.classList.remove("grabbing", "grab-group");
	dragState = null;
	dragging = false;
});

window.addEventListener("keydown", (e) => {
	if (e.key === "Escape") {
		clearMultiSel();
		closeSidePanel();
	}
});

container.addEventListener("mousemove", updateHover);
container.addEventListener("mouseleave", () => { tooltip.style.display = "none"; });

container.addEventListener("transitionend", (e) => {
	if (e.propertyName === "width") scheduleResize();
});

function resetView() {
	scale = 0.48;
	tx = 60;
	ty = 40;
	multiSel = [];
	updateAlignBar();
	hiddenEdgeNodes.clear();
	for (const g of Object.keys(groupOffsets)) groupOffsets[g] = { dx: 0, dy: 0 };
	for (const [f, p] of Object.entries(INIT_POS)) positions[f] = { x: p.x, y: p.y };
	closeSidePanel();
}

function onSearch(q) {
	searchQuery = q.trim();
	if (searchQuery) {
		const match = Object.keys(NODES_DATA).find((f) => f.toLowerCase().includes(searchQuery.toLowerCase()));
		if (match) {
			const p = nodePos(match);
			tx = canvas.offsetWidth / 2 - (p.x + NODE_W / 2) * scale;
			ty = canvas.offsetHeight / 2 - (p.y + NODE_H / 2) * scale;
		}
	}
	draw();
}

function buildLegend() {
	const el = document.getElementById("legend");
	if (!el) return;
	const present = new Set(Object.values(NODES_DATA).map((n) => n.group));
	el.innerHTML = Object.keys(COLORS)
		.filter((g) => g !== "other" && present.has(g))
		.map((g) => {
			const c = COLORS[g];
			return `<div class="leg"><div class="leg-dot" style="background:${c.bg};border:1px solid ${c.border}"></div><span>${escapeHtml(g)}</span></div>`;
		})
		.join("");
}

window.addEventListener("resize", scheduleResize);

function main() {
	hydrateIcons();
	if (typeof PROJECT_TITLE !== "undefined") {
		document.title = PROJECT_TITLE;
		const t = document.getElementById("proj-title-text");
		if (t) t.textContent = `${PROJECT_TITLE} — Carte des dépendances`;
	}
	if (typeof PROJECT_SUBTITLE !== "undefined") {
		const s = document.getElementById("proj-subtitle");
		if (s) s.textContent = PROJECT_SUBTITLE;
	}
	buildLegend();
	resize();
}

main();
