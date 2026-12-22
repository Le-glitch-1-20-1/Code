(function ()
{
	'use strict';

	const MAX_SEARCH_RESULTS = 500;

	const ICONS = {
		folder: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M5 4h4l3 3h7a2 2 0 0 1 2 2v8a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-11a2 2 0 0 1 2 -2"/></svg>`,
		folderOpen: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M5 19l2.757 -7.351a1 1 0 0 1 .936 -.649h12.307a1 1 0 0 1 .986 1.164l-.996 5.211a2 2 0 0 1 -1.964 1.625h-14.026a2 2 0 0 1 -2 -2v-11a2 2 0 0 1 2 -2h4l3 3h7a2 2 0 0 1 2 2v2"/></svg>`,
		arrowDashRight: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler icons-tabler-outline icon-tabler-arrow-narrow-right-dashed"><path stroke="none" d="M0 0h24v24H0z" fill="none" /><path d="M5 12h.5m3 0h1.5m3 0h6" /><path d="M15 16l4 -4" /><path d="M15 8l4 4" /></svg>`,
		cornerDownRight: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler icons-tabler-outline icon-tabler-corner-down-right"><path stroke="none" d="M0 0h24v24H0z" fill="none" /><path d="M6 6v6a3 3 0 0 0 3 3h10l-4 -4m0 8l4 -4" /></svg>`,
		sidebarCollapse: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler icons-tabler-outline icon-tabler-layout-sidebar-left-collapse"><path stroke="none" d="M0 0h24v24H0z" fill="none" /><path d="M4 6a2 2 0 0 1 2 -2h12a2 2 0 0 1 2 2v12a2 2 0 0 1 -2 2h-12a2 2 0 0 1 -2 -2l0 -12" /><path d="M9 4v16" /><path d="M15 10l-2 2l2 2" /></svg>`,
		link: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler icons-tabler-outline icon-tabler-link"><path stroke="none" d="M0 0h24v24H0z" fill="none" /><path d="M9 15l6 -6" /><path d="M11 6l.463 -.536a5 5 0 0 1 7.071 7.072l-.534 .464" /><path d="M13 18l-.397 .534a5.068 5.068 0 0 1 -7.127 0a4.972 4.972 0 0 1 0 -7.071l.524 -.463" /></svg>`,
		upperExt: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler icons-tabler-outline icon-tabler-arrow-bar-up" title="upper"><path stroke="none" d="M0 0h24v24H0z" fill="none" /><path d="M12 4l0 10" /><path d="M12 4l4 4" /><path d="M12 4l-4 4" /><path d="M4 20l16 0" /></svg>`,
		sun: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M14.828 14.828a4 4 0 1 0 -5.656 -5.656a4 4 0 0 0 5.656 5.656"/><path d="M6.343 17.657l-1.414 1.414"/><path d="M6.343 6.343l-1.414 -1.414"/><path d="M17.657 6.343l1.414 -1.414"/><path d="M17.657 17.657l1.414 1.414"/><path d="M4 12h-2"/><path d="M12 4v-2"/><path d="M20 12h2"/><path d="M12 20v2"/></svg>`,
		moon: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M12 3c.132 0 .263 0 .393 0a7.5 7.5 0 0 0 7.92 12.446a9 9 0 1 1 -8.313 -12.454l0 .008"/></svg>`,
		file: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M14 3v4a1 1 0 0 0 1 1h4"/><path d="M17 21h-10a2 2 0 0 1 -2 -2v-14a2 2 0 0 1 2 -2h7l5 5v11a2 2 0 0 1 -2 2"/></svg>`,
		floppy: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M6 4h10l4 4v10a2 2 0 0 1 -2 2h-12a2 2 0 0 1 -2 -2v-12a2 2 0 0 1 2 -2"/><path d="M10 14a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M14 4l0 4l-6 0l0 -4"/></svg>`,
		imac: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M3 4a1 1 0 0 1 1 -1h16a1 1 0 0 1 1 1v12a1 1 0 0 1 -1 1h-16a1 1 0 0 1 -1 -1v-12"/><path d="M3 13h18"/><path d="M8 21h8"/><path d="M10 17l-.5 4"/><path d="M14 17l.5 4"/></svg>`,
		hourglass: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler hourglass-anim" aria-hidden="true" title="timer"><path stroke="none" d="M0 0h24v24H0z" fill="none" /><path class="sand-high" d="M6.5 7h11" /><path class="sand-low" d="M6.5 17h11" /><path d="M6 20v-2a6 6 0 1 1 12 0v2a1 1 0 0 1 -1 1h-10a1 1 0 0 1 -1 -1" /><path d="M6 4v2a6 6 0 1 0 12 0v-2a1 1 0 0 0 -1 -1h-10a1 1 0 0 0 -1 1" /></svg>`,
		search: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M3 10a7 7 0 1 0 14 0a7 7 0 1 0 -14 0"/><path d="M21 21l-6 -6"/></svg>`,
		copy: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M9 5h-2a2 2 0 0 0 -2 2v12a2 2 0 0 0 2 2h10a2 2 0 0 0 2 -2v-12a2 2 0 0 0 -2 -2h-2"/><path d="M9 5a2 2 0 0 1 2 -2h2a2 2 0 0 1 2 2a2 2 0 0 1 -2 2h-2a2 2 0 0 1 -2 -2"/><path d="M9 12h6"/><path d="M9 16h6"/></svg>`,
		check: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M5 12l5 5l10 -10"/></svg>`,
		arrowUp: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M9 20v-8h-3.586a1 1 0 0 1 -.707 -1.707l6.586 -6.586a1 1 0 0 1 1.414 0l6.586 6.586a1 1 0 0 1 -.707 1.707h-3.586v8a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1"/></svg>`,
		arrowDown: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M15 4v8h3.586a1 1 0 0 1 .707 1.707l-6.586 6.586a1 1 0 0 1 -1.414 0l-6.586 -6.586a1 1 0 0 1 .707 -1.707h3.586v-8a1 1 0 0 1 1 -1h4a1 1 0 0 1 1 1"/></svg>`
	};

	window.ICONS = ICONS;
	window.iconHtml = function (name, extraClass = '')
	{
		const svg = ICONS[name] || '';
		return svg.replace('class="icon icon-tabler', `class="ui-icon ${extraClass} icon icon-tabler`);
	};

	function escapeHtml(str)
	{
		return String(str ?? '')
			.replace(/&/g, '&amp;')
			.replace(/</g, '&lt;')
			.replace(/>/g, '&gt;')
			.replace(/"/g, '&quot;')
			.replace(/'/g, '&#39;');
	}

	window.escapeHtml = escapeHtml;

	function toggleGroupHtml(extraClass = '')
	{
		return `<span class="toggle-group ${extraClass}" title="arrow close/open">` +
			iconHtml('arrowDashRight', 'ui-icon-sm') +
			iconHtml('cornerDownRight', 'ui-icon-sm hidden-icon') +
			`</span>`;
	}

	window.toggleGroupHtml = toggleGroupHtml;

	function copyText(text, label)
	{
		if (navigator.clipboard && navigator.clipboard.writeText)
		{
			navigator.clipboard.writeText(text)
				.then(() => showToast('check', `${label} : ${text}`))
				.catch(() => fallbackCopy(text, label));
		}
		else
		{
			fallbackCopy(text, label);
		}
	}

	function fallbackCopy(text, label)
	{
		const ta = document.createElement('textarea');
		ta.value = text;
		ta.style.position = 'fixed';
		ta.style.opacity = '0';
		document.body.appendChild(ta);
		ta.select();
		try { document.execCommand('copy'); } catch (_) {}
		document.body.removeChild(ta);
		showToast('check', `${label} : ${text}`);
	}

	window.copyText = copyText;

	function createCopyPathButton(fullPath)
	{
		const btn = document.createElement('button');
		btn.type = 'button';
		btn.className = 'copy-path-btn';
		btn.title = 'Copier le chemin complet';
		btn.innerHTML = `${iconHtml('link', 'ui-icon-sm')} chemin`;
		btn.addEventListener('click', (e) =>
		{
			e.stopPropagation();
			copyText(fullPath, 'Chemin copié');
		});
		return btn;
	}

	function initStaticIcons()
	{
		const titleIcon = document.getElementById('titleIcon');
		const searchIcon = document.getElementById('searchIcon');
		const loadingIcon = document.getElementById('loadingIcon');
		const collapseAllIcon = document.getElementById('collapseAllIcon');
		const sortDirBtn = document.getElementById('sortDirBtn');

		if (titleIcon) titleIcon.innerHTML = iconHtml('folder');
		if (searchIcon) searchIcon.innerHTML = iconHtml('search', 'ui-icon-sm');
		if (loadingIcon) loadingIcon.innerHTML = iconHtml('hourglass');
		if (collapseAllIcon) collapseAllIcon.innerHTML = iconHtml('sidebarCollapse', 'ui-icon-sm');
		if (sortDirBtn) sortDirBtn.innerHTML = iconHtml('arrowUp', 'ui-icon-sm');
	}

	function setLoadingState(visible, message = 'Chargement en cours…')
	{
		const loader = document.getElementById('loading-indicator');
		const loaderIcon = document.getElementById('loadingIcon');
		const loaderText = document.getElementById('loadingText');
		if (!loader) return;
		if (visible)
		{
			if (loaderIcon && !loaderIcon.innerHTML) loaderIcon.innerHTML = iconHtml('hourglass');
			if (loaderText) loaderText.textContent = message;
			loader.style.display = 'flex';
		}
		else
		{
			loader.style.display = 'none';
		}
	}

	window.setLoadingState = setLoadingState;

	function peuplerMenuExtensions()
	{
		const select = document.getElementById('searchExtension');
		if (!select) return;
		const frag = document.createDocumentFragment();
		const sourceExts = Array.isArray(window.EXTENSIONS) ? window.EXTENSIONS : [];
		const uniqueLower = Array.from(
			new Set(sourceExts.map(ext => String(ext || '').toLowerCase()).filter(Boolean))
		).sort();
		uniqueLower.forEach(ext =>
		{
			const opt = document.createElement('option');
			opt.value = ext;
			opt.textContent = ext;
			frag.appendChild(opt);
		});
		select.appendChild(frag);
	}

	function construireArbre(lignes)
	{
		const racine = {};
		for (const item of lignes)
		{
			const parties = item.p ? item.p.split('/') : [];
			let noeud = racine;
			for (const partie of parties)
			{
				if (!noeud[partie]) noeud[partie] = {};
				noeud = noeud[partie];
			}
			if (!noeud._fichiers) noeud._fichiers = [];
			noeud._fichiers.push(item);
		}
		return racine;
	}

	function compterFichiersArbre(arbre)
	{
		let total = arbre._fichiers ? arbre._fichiers.length : 0;
		for (const [nom, sous] of Object.entries(arbre))
		{
			if (nom !== '_fichiers') total += compterFichiersArbre(sous);
		}
		return total;
	}

	function creerFichier(item, fullPath = '')
	{
		const div = document.createElement('div');
		div.className = 'fichier';
		const rawExt = item.e || '';
		const extLower = rawExt.toLowerCase();
		const hasUpper = rawExt !== extLower;
		const bytes = typeof item.s === 'number' ? item.s : toBytes(item.t, item.u);

		div.dataset.n = item.n;
		div.dataset.e = extLower;
		div.dataset.s = String(bytes);
		div.title = 'Cliquer pour copier le nom';

		const upperIcon = hasUpper
			? `<span class="upper-ext-icon" title="Extension avec majuscule : .${escapeHtml(rawExt)}">${iconHtml('upperExt', 'ui-icon-sm')}</span>`
			: '';
		const badge = `<span class="ext-badge" data-ext="${escapeHtml(extLower)}">${escapeHtml(extLower || '—')}</span>`;
		const pathHtml = fullPath ? `<span class="search-path" title="${escapeHtml(fullPath)}">${escapeHtml(fullPath)}</span>` : '';

		div.innerHTML =
			`<span class="nom">${escapeHtml(item.n)}</span>` +
			pathHtml +
			`<span class="copy-hint">${iconHtml('copy', 'ui-icon-sm')} copier</span>` +
			`<div class="infos">${upperIcon}${badge}<span class="taille">${escapeHtml(item.t)} ${escapeHtml(item.u)}</span></div>`;

		if (fullPath)
		{
			const fileFullPath = `${fullPath}/${item.n}${rawExt ? '.' + rawExt : ''}`;
			div.querySelector('.infos').prepend(createCopyPathButton(fileFullPath));
		}

		div.addEventListener('click', () =>
		{
			const nom = (item.n || '') + (rawExt ? '.' + rawExt : '');
			copyText(nom, 'Nom copié');
		});
		return div;
	}

	function creerNoeud(arbre, label, isRoot = false, parentPath = '')
	{
		const fragment = document.createDocumentFragment();
		const fullPath = parentPath ? `${parentPath}/${label}` : label;

		const divDossier = document.createElement('div');
		divDossier.className = 'dossier';
		divDossier.dataset.kind = isRoot ? 'root' : 'folder';

		const toggleSpan = document.createElement('span');
		toggleSpan.className = 'dossier-toggle';
		toggleSpan.innerHTML = toggleGroupHtml();

		const iconSpan = document.createElement('span');
		iconSpan.className = 'dossier-icon';
		iconSpan.innerHTML = isRoot ? iconHtml('imac') : iconHtml('folder');

		const labelSpan = document.createElement('span');
		labelSpan.textContent = label;

		const actionsSpan = document.createElement('span');
		actionsSpan.className = 'dossier-actions';

		const nbTotal = compterFichiersArbre(arbre);
		const countSpan = document.createElement('span');
		countSpan.className = 'dossier-count';
		countSpan.textContent = nbTotal + (nbTotal > 1 ? ' fichiers' : ' fichier');

		actionsSpan.appendChild(countSpan);
		actionsSpan.appendChild(createCopyPathButton(fullPath));

		divDossier.appendChild(toggleSpan);
		divDossier.appendChild(iconSpan);
		divDossier.appendChild(labelSpan);
		divDossier.appendChild(actionsSpan);

		const divContenu = document.createElement('div');
		divContenu.className = 'contenuDossier';
		if (arbre._fichiers)
		{
			for (const item of arbre._fichiers)
			{
				divContenu.appendChild(creerFichier(item));
			}
		}

		const sousDossiers = Object.entries(arbre).filter(([nom]) => nom !== '_fichiers');
		let sousRenduFait = false;
		function rendreSousDossiers()
		{
			if (sousRenduFait) return;
			sousRenduFait = true;
			const frag = document.createDocumentFragment();
			for (const [nom, sous] of sousDossiers)
			{
				frag.appendChild(creerNoeud(sous, nom, false, fullPath));
			}
			divContenu.appendChild(frag);
		}

		divDossier.addEventListener('click', () =>
		{
			rendreSousDossiers();
			toggleDossier(divDossier);
		});

		fragment.appendChild(divDossier);
		fragment.appendChild(divContenu);
		return fragment;
	}

	function rendreTout()
	{
		const content = document.getElementById('content');
		const entries = Object.entries(window.DATA || {});
		let index = 0;

		function rendreProchaine()
		{
			if (index >= entries.length)
			{
				setLoadingState(false);
				if (typeof afficherStats === 'function') afficherStats();
				return;
			}
			const [label, lignes] = entries[index++];
			const arbre = construireArbre(Array.isArray(lignes) ? lignes : []);
			content.appendChild(creerNoeud(arbre, label, true, ''));
			setLoadingState(true, `Chargement… ${index} / ${entries.length}`);
			requestAnimationFrame(rendreProchaine);
		}

		setLoadingState(true, 'Chargement en cours…');
		requestAnimationFrame(rendreProchaine);
	}

	function initShortcuts()
	{
		document.addEventListener('keydown', (e) =>
		{
			const input = document.getElementById('searchName');
			if (!input) return;

			if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'k')
			{
				e.preventDefault();
				input.focus();
				input.select();
				return;
			}

			const tag = (e.target && e.target.tagName) ? e.target.tagName.toLowerCase() : '';
			const isTyping = tag === 'input' || tag === 'textarea' || tag === 'select';

			if (e.key === '/' && !isTyping)
			{
				e.preventDefault();
				input.focus();
				return;
			}

			if (e.key === 'Escape' && document.activeElement === input)
			{
				clearSearch();
			}
		});
	}

	window.initReport = function ()
	{
		if (window.__reportInitialized) return;
		window.__reportInitialized = true;
		window.DATA = window.DATA || {};
		window.EXTENSIONS = window.EXTENSIONS || [];
		initStaticIcons();
		applyStoredTheme();
		peuplerMenuExtensions();
		initShortcuts();
		rendreTout();
	};

	document.addEventListener('DOMContentLoaded', () =>
	{
		if (Array.isArray(window.EXTENSIONS) || Object.keys(window.DATA || {}).length > 0)
		{
			window.initReport();
		}
	});
})();

let sortMode = 'nom';
let sortAsc = true;
let searchTimer = null;
let toastTimer = null;
let searchWorker = null;
let searchJobId = 0;

function updateThemeIcon(isDark)
{
	const btn = document.querySelector('.theme-toggle');
	if (!btn) return;
	btn.innerHTML = isDark ? window.iconHtml('sun') : window.iconHtml('moon');
}

function toggleTheme()
{
	const isDark = document.documentElement.getAttribute('data-theme') === 'dark';
	const nextDark = !isDark;
	document.documentElement.setAttribute('data-theme', nextDark ? 'dark' : '');
	updateThemeIcon(nextDark);
	localStorage.setItem('theme', nextDark ? 'dark' : 'light');
}

function applyStoredTheme()
{
	const saved = localStorage.getItem('theme') || 'light';
	const isDark = saved === 'dark';
	if (isDark)
	{
		document.documentElement.setAttribute('data-theme', 'dark');
	}
	updateThemeIcon(isDark);
}

function syncFolderIcon(dossierEl, expanded)
{
	if (dossierEl.dataset.kind === 'root') return;
	const iconSpan = dossierEl.querySelector('.dossier-icon');
	if (iconSpan)
	{
		iconSpan.innerHTML = expanded ? window.iconHtml('folderOpen') : window.iconHtml('folder');
	}
}

function updateClearButton()
{
	const input = document.getElementById('searchName');
	const btn = document.getElementById('clearSearchBtn');
	if (!input || !btn) return;
	btn.classList.toggle('visible', input.value.length > 0);
}

function clearSearch()
{
	clearTimeout(searchTimer);
	const input = document.getElementById('searchName');
	if (input)
	{
		input.value = '';
		input.focus();
	}
	updateClearButton();
	filterFiles();
}

function collapseAllTree()
{
	clearTimeout(searchTimer);
	const searchName = document.getElementById('searchName');
	const searchExt = document.getElementById('searchExtension');
	if (searchName) searchName.value = '';
	if (searchExt) searchExt.value = '';
	updateClearButton();

	const resultsEl = document.getElementById('search-results');
	const contentEl = document.getElementById('content');
	const countEl = document.getElementById('statVisibles');
	if (resultsEl)
	{
		resultsEl.style.display = 'none';
		resultsEl.innerHTML = '';
	}
	if (contentEl) contentEl.style.display = '';
	if (countEl) countEl.style.display = 'none';
	window.setLoadingState(false);

	document.querySelectorAll('.contenuDossier.visible').forEach(c => c.classList.remove('visible'));
	document.querySelectorAll('.dossier.expanded').forEach(d =>
	{
		d.classList.remove('expanded');
		syncFolderIcon(d, false);
	});
	showToast('check', 'Tous les dossiers ont été refermés');
}

function toggleDossier(element)
{
	const contenu = element.nextElementSibling;
	if (!contenu) return;
	const isVisible = contenu.classList.contains('visible');
	if (isVisible)
	{
		contenu.classList.remove('visible');
		element.classList.remove('expanded');
		syncFolderIcon(element, false);
	}
	else
	{
		contenu.classList.add('visible');
		element.classList.add('expanded');
		syncFolderIcon(element, true);
	}
}

function showToast(iconName, msg)
{
	const toast = document.getElementById('toast');
	const toastIcon = document.getElementById('toastIcon');
	const toastText = document.getElementById('toastText');
	if (!toast) return;
	if (toastIcon) toastIcon.innerHTML = window.iconHtml(iconName, 'ui-icon-sm');
	if (toastText) toastText.textContent = msg;
	toast.classList.add('show');
	clearTimeout(toastTimer);
	toastTimer = setTimeout(() => toast.classList.remove('show'), 2500);
}

function parseSizeQuery(raw)
{
	const match = String(raw || '').trim().match(/^(\d+(?:[.,]\d+)?)\s*(o|b|ko|kb|mo|mb|go|gb|to|tb)?$/i);
	if (!match) return null;
	const num = parseFloat(match[1].replace(',', '.'));
	const unit = (match[2] || 'mo').toLowerCase();
	switch (unit)
	{
		case 'o': case 'b': return num;
		case 'ko': case 'kb': return num * 1024;
		case 'mo': case 'mb': return num * 1024 * 1024;
		case 'go': case 'gb': return num * 1024 * 1024 * 1024;
		case 'to': case 'tb': return num * 1024 * 1024 * 1024 * 1024;
		default: return num;
	}
}

function parseSearchQuery(rawQuery)
{
	const tokens = String(rawQuery || '').trim().split(/\s+/).filter(Boolean);
	const query = {
		terms: [],
		globExts: [],
		excludeExts: [],
		minBytes: null,
		maxBytes: null,
		pathTerms: []
	};
	for (const tok of tokens)
	{
		const lower = tok.toLowerCase();
		if (lower.startsWith('*.') && lower.length > 2)
		{
			query.globExts.push(lower.slice(2));
		}
		else if (lower.startsWith('-') && lower.length > 1)
		{
			query.excludeExts.push(lower.slice(1).replace(/^\./, ''));
		}
		else if (lower.startsWith('min:'))
		{
			const bytes = parseSizeQuery(lower.slice(4));
			if (bytes !== null) query.minBytes = bytes;
		}
		else if (lower.startsWith('max:'))
		{
			const bytes = parseSizeQuery(lower.slice(4));
			if (bytes !== null) query.maxBytes = bytes;
		}
		else if (lower.startsWith('path:') && lower.length > 5)
		{
			query.pathTerms.push(lower.slice(5));
		}
		else
		{
			query.terms.push(lower);
		}
	}
	return query;
}

function toBytes(val, unite)
{
	const n = parseFloat(String(val || '0').replace(',', '.'));
	if (Number.isNaN(n)) return 0;
	switch ((unite || '').toLowerCase())
	{
		case 'o':  return n;
		case 'ko': return n * 1024;
		case 'mo': return n * 1024 * 1024;
		case 'go': return n * 1024 * 1024 * 1024;
		case 'to': return n * 1024 * 1024 * 1024 * 1024;
		default:   return n;
	}
}

const WORKER_SOURCE = `
self.onmessage = function (e) {
	const { jobId, data, parsed, scope, extFilter, sortMode, sortAsc, maxResults } = e.data;
	const searchFolders = scope === 'both' || scope === 'folder';
	const searchFiles = scope === 'both' || scope === 'file';
	const matchedFolders = new Map();
	const matchedFiles = [];
	let totalFilesMatches = 0;

	function toBytesLocal(item) {
		if (typeof item.s === 'number') return item.s;
		const n = parseFloat(String(item.t || '0').replace(',', '.'));
		if (Number.isNaN(n)) return 0;
		switch ((item.u || '').toLowerCase()) {
			case 'o': return n;
			case 'ko': return n * 1024;
			case 'mo': return n * 1048576;
			case 'go': return n * 1073741824;
			case 'to': return n * 1099511627776;
			default: return n;
		}
	}

	const hasNameCriteria = parsed.terms.length > 0 || parsed.globExts.length > 0 ||
		parsed.excludeExts.length > 0 || parsed.minBytes !== null ||
		parsed.maxBytes !== null || parsed.pathTerms.length > 0;
	for (const [rootLabel, lignes] of Object.entries(data || {})) {
		if (!Array.isArray(lignes)) continue;
		const rootLower = String(rootLabel).toLowerCase();
		if (searchFolders && hasNameCriteria && parsed.terms.every(t => rootLower.includes(t)) && parsed.pathTerms.every(p => rootLower.includes(p))) {
			matchedFolders.set(rootLabel, { label: rootLabel, path: rootLabel });
		}
		for (const item of lignes) {
			const rawExt = item.e || '';
			const extLower = rawExt.toLowerCase();
			const matchExt = extFilter === ''
				? true
				: extFilter === '__noext__'
				? extLower === ''
				: extLower === extFilter;
			const relPath = item.p || '';
			const fullPath = relPath ? (rootLabel + '/' + relPath) : rootLabel;
			const fullPathLower = fullPath.toLowerCase();
			if (searchFolders && hasNameCriteria && relPath) {
				const parts = relPath.split('/');
				let acc = rootLabel;
				for (const part of parts) {
					const folderPath = acc + '/' + part;
					const partLower = part.toLowerCase();
					const folderPathLower = folderPath.toLowerCase();
					const okTerms = parsed.terms.every(t => partLower.includes(t) || folderPathLower.includes(t));
					const okPath = parsed.pathTerms.every(p => folderPathLower.includes(p));
					if (okTerms && okPath && !matchedFolders.has(folderPath)) {
						matchedFolders.set(folderPath, { label: part, path: folderPath });
					}
					acc = folderPath;
				}
			}
			if (!searchFiles || !matchExt) continue;
			const bytes = toBytesLocal(item);
			if (parsed.minBytes !== null && bytes < parsed.minBytes) continue;
			if (parsed.maxBytes !== null && bytes > parsed.maxBytes) continue;
			if (parsed.globExts.length > 0 && !parsed.globExts.includes(extLower)) continue;
			if (parsed.excludeExts.length > 0 && parsed.excludeExts.includes(extLower)) continue;
			if (parsed.pathTerms.length > 0 && !parsed.pathTerms.every(p => fullPathLower.includes(p))) continue;
			const nomLower = (item.n || '').toLowerCase();
			const fullNameLower = rawExt ? (nomLower + '.' + extLower) : nomLower;
			const okTerms = parsed.terms.every(t => nomLower.includes(t) || fullNameLower.includes(t) || fullPathLower.includes(t));
			if (!okTerms) continue;
			totalFilesMatches++;
			if (matchedFiles.length < maxResults) {
				matchedFiles.push({ item, fullPath, bytes });
			}
		}
	}
	matchedFiles.sort((a, b) => {
		if (sortMode === 'nom') {
			const va = (a.item.n || '').toLowerCase();
			const vb = (b.item.n || '').toLowerCase();
			return sortAsc ? va.localeCompare(vb) : vb.localeCompare(va);
		}
		if (sortMode === 'ext') {
			const va = (a.item.e || '').toLowerCase();
			const vb = (b.item.e || '').toLowerCase();
			return sortAsc ? va.localeCompare(vb) : vb.localeCompare(va);
		}
		if (sortMode === 'taille') {
			return sortAsc ? (a.bytes - b.bytes) : (b.bytes - a.bytes);
		}
		return 0;
	});
	const folderList = searchFolders ? Array.from(matchedFolders.values()).slice(0, maxResults) : [];
	self.postMessage({
		jobId,
		totalFilesMatches,
		totalFoldersMatches: matchedFolders.size,
		folderList,
		matchedFiles
	});
};
`;

function getSearchWorker()
{
	if (searchWorker !== null) return searchWorker;
	if (typeof Worker === 'undefined' || typeof Blob === 'undefined' || typeof URL === 'undefined')
	{
		searchWorker = false;
		return false;
	}
	try
	{
		const blob = new Blob([WORKER_SOURCE], { type: 'application/javascript' });
		const url = URL.createObjectURL(blob);
		searchWorker = new Worker(url);
		URL.revokeObjectURL(url);
		return searchWorker;
	}
	catch (_)
	{
		searchWorker = false;
		return false;
	}
}

function scheduleFilterFiles()
{
	clearTimeout(searchTimer);
	updateClearButton();
	const rawName = (document.getElementById('searchName')?.value || '').trim();
	const extFilter = (document.getElementById('searchExtension')?.value || '').toLowerCase();
	if (rawName || extFilter)
	{
		window.setLoadingState(true, 'Recherche en cours…');
	}
	searchTimer = setTimeout(filterFiles, 180);
}

function renderSearchResults(payload, scope, rawName)
{
	const contentEl = document.getElementById('content');
	const resultsEl = document.getElementById('search-results');
	const countEl = document.getElementById('statVisibles');
	if (!resultsEl || !contentEl || !countEl) return;
	const searchFolders = scope === 'both' || scope === 'folder';
	const searchFiles = scope === 'both' || scope === 'file';
	const { totalFilesMatches, totalFoldersMatches, folderList, matchedFiles } = payload;
	const frag = document.createDocumentFragment();
	const header = document.createElement('div');
	header.className = 'search-results-header';
	const truncatedNote = totalFilesMatches > 500
		? ' (affichage limité aux 500 premiers fichiers)'
		: '';
	const partsSummary = [];
	if (searchFiles) partsSummary.push(`<strong>${totalFilesMatches}</strong> fichier(s)`);
	if (searchFolders && rawName) partsSummary.push(`<strong>${totalFoldersMatches}</strong> dossier(s)`);
	header.innerHTML = `<span>Résultats : ${partsSummary.join(' · ') || '0 résultat'}${truncatedNote}</span>`;
	frag.appendChild(header);
	if (folderList.length > 0)
	{
		const fTitle = document.createElement('div');
		fTitle.className = 'search-section-title';
		fTitle.textContent = 'Dossiers correspondants';
		frag.appendChild(fTitle);
		for (const f of folderList)
		{
			const row = document.createElement('div');
			row.className = 'dossier';
			row.title = 'Cliquer pour copier le chemin';
			row.innerHTML =
				`<span class="dossier-icon">${window.iconHtml('folder')}</span>` +
				`<span>${window.escapeHtml(f.label)}</span>` +
				`<span class="dossier-actions"><span class="dossier-count">${window.escapeHtml(f.path)}</span></span>`;
			row.querySelector('.dossier-actions').appendChild(
				(function () {
					const btn = document.createElement('button');
					btn.type = 'button';
					btn.className = 'copy-path-btn';
					btn.title = 'Copier le chemin complet';
					btn.innerHTML = `${window.iconHtml('link', 'ui-icon-sm')} chemin`;
					btn.addEventListener('click', (e) => { e.stopPropagation(); window.copyText(f.path, 'Chemin copié'); });
					return btn;
				})()
			);
			row.addEventListener('click', () => window.copyText(f.path, 'Chemin copié'));
			frag.appendChild(row);
		}
	}
	if (searchFiles && matchedFiles.length > 0)
	{
		const filesTitle = document.createElement('div');
		filesTitle.className = 'search-section-title';
		filesTitle.textContent = 'Fichiers correspondants';
		frag.appendChild(filesTitle);
		for (const { item, fullPath } of matchedFiles)
		{
			const div = document.createElement('div');
			div.className = 'fichier';
			const rawExt = item.e || '';
			const extLower = rawExt.toLowerCase();
			const hasUpper = rawExt !== extLower;
			const upperIcon = hasUpper
				? `<span class="upper-ext-icon" title="Extension avec majuscule : .${window.escapeHtml(rawExt)}">${window.iconHtml('upperExt', 'ui-icon-sm')}</span>`
				: '';
			const badge = `<span class="ext-badge" data-ext="${window.escapeHtml(extLower)}">${window.escapeHtml(extLower || '—')}</span>`;
			const fileFullPath = `${fullPath}/${item.n}${rawExt ? '.' + rawExt : ''}`;
			div.innerHTML =
				`<span class="nom">${window.escapeHtml(item.n)}</span>` +
				`<span class="search-path" title="${window.escapeHtml(fullPath)}">${window.escapeHtml(fullPath)}</span>` +
				`<span class="copy-hint">${window.iconHtml('copy', 'ui-icon-sm')} copier</span>` +
				`<div class="infos">${upperIcon}${badge}<span class="taille">${window.escapeHtml(item.t)} ${window.escapeHtml(item.u)}</span></div>`;
			const copyBtn = document.createElement('button');
			copyBtn.type = 'button';
			copyBtn.className = 'copy-path-btn';
			copyBtn.title = 'Copier le chemin complet';
			copyBtn.innerHTML = `${window.iconHtml('link', 'ui-icon-sm')} chemin`;
			copyBtn.addEventListener('click', (e) => { e.stopPropagation(); window.copyText(fileFullPath, 'Chemin copié'); });
			div.querySelector('.infos').prepend(copyBtn);
			div.addEventListener('click', () =>
			{
				const nom = (item.n || '') + (rawExt ? '.' + rawExt : '');
				window.copyText(nom, 'Nom copié');
			});
			frag.appendChild(div);
		}
	}
	resultsEl.innerHTML = '';
	resultsEl.appendChild(frag);
	resultsEl.style.display = '';
	contentEl.style.display = 'none';
	countEl.innerHTML = `${window.iconHtml('search', 'ui-icon-sm')} ${partsSummary.join(' · ') || '0 résultat'}`;
	countEl.style.display = '';
	window.setLoadingState(false);
}

function filterFiles()
{
	const rawName = (document.getElementById('searchName')?.value || '').trim();
	const scope = document.getElementById('searchScope')?.value || 'both';
	const extFilter = (document.getElementById('searchExtension')?.value || '').toLowerCase();
	const contentEl = document.getElementById('content');
	const resultsEl = document.getElementById('search-results');
	const countEl = document.getElementById('statVisibles');
	if (!rawName && !extFilter)
	{
		if (resultsEl) { resultsEl.style.display = 'none'; resultsEl.innerHTML = ''; }
		if (contentEl) contentEl.style.display = '';
		if (countEl) countEl.style.display = 'none';
		window.setLoadingState(false);
		return;
	}
	const parsed = parseSearchQuery(rawName);
	const jobId = ++searchJobId;
	const worker = getSearchWorker();
	if (worker)
	{
		worker.onmessage = (e) =>
		{
			if (e.data.jobId !== searchJobId) return;
			renderSearchResults(e.data, scope, rawName);
		};
		worker.onerror = () =>
		{
			searchWorker = false;
			filterFiles();
		};
		worker.postMessage({
			jobId,
			data: window.DATA || {},
			parsed,
			scope,
			extFilter,
			sortMode,
			sortAsc,
			maxResults: 500
		});
		return;
	}
	const searchFolders = scope === 'both' || scope === 'folder';
	const searchFiles = scope === 'both' || scope === 'file';
	const matchedFolders = new Map();
	const matchedFiles = [];
	let totalFilesMatches = 0;
	const hasNameCriteria = parsed.terms.length > 0 || parsed.globExts.length > 0 ||
		parsed.excludeExts.length > 0 || parsed.minBytes !== null ||
		parsed.maxBytes !== null || parsed.pathTerms.length > 0;
	for (const [rootLabel, lignes] of Object.entries(window.DATA || {}))
	{
		if (!Array.isArray(lignes)) continue;
		const rootLower = String(rootLabel).toLowerCase();
		if (searchFolders && hasNameCriteria && parsed.terms.every(t => rootLower.includes(t)) && parsed.pathTerms.every(p => rootLower.includes(p)))
		{
			matchedFolders.set(rootLabel, { label: rootLabel, path: rootLabel });
		}
		for (const item of lignes)
		{
			const rawExt = item.e || '';
			const extLower = rawExt.toLowerCase();
			const matchExt = extFilter === '' ? true : extFilter === '__noext__' ? extLower === '' : extLower === extFilter;
			const fullPath = item.p ? `${rootLabel}/${item.p}` : rootLabel;
			const fullPathLower = fullPath.toLowerCase();
			if (searchFolders && hasNameCriteria && item.p)
			{
				let acc = rootLabel;
				for (const part of item.p.split('/'))
				{
					const folderPath = `${acc}/${part}`;
					const partLower = part.toLowerCase();
					const folderPathLower = folderPath.toLowerCase();
					if (parsed.terms.every(t => partLower.includes(t) || folderPathLower.includes(t)) &&
						parsed.pathTerms.every(p => folderPathLower.includes(p)) &&
						!matchedFolders.has(folderPath))
					{
						matchedFolders.set(folderPath, { label: part, path: folderPath });
					}
					acc = folderPath;
				}
			}
			if (!searchFiles || !matchExt) continue;
			const bytes = typeof item.s === 'number' ? item.s : toBytes(item.t, item.u);
			if (parsed.minBytes !== null && bytes < parsed.minBytes) continue;
			if (parsed.maxBytes !== null && bytes > parsed.maxBytes) continue;
			if (parsed.globExts.length > 0 && !parsed.globExts.includes(extLower)) continue;
			if (parsed.excludeExts.length > 0 && parsed.excludeExts.includes(extLower)) continue;
			if (parsed.pathTerms.length > 0 && !parsed.pathTerms.every(p => fullPathLower.includes(p))) continue;
			const nomLower = (item.n || '').toLowerCase();
			const fullNameLower = rawExt ? `${nomLower}.${extLower}` : nomLower;
			if (!parsed.terms.every(t => nomLower.includes(t) || fullNameLower.includes(t) || fullPathLower.includes(t))) continue;
			totalFilesMatches++;
			if (matchedFiles.length < 500) matchedFiles.push({ item, fullPath, bytes });
		}
	}
	matchedFiles.sort((a, b) =>
	{
		if (sortMode === 'nom') return sortAsc ? (a.item.n || '').localeCompare(b.item.n || '') : (b.item.n || '').localeCompare(a.item.n || '');
		if (sortMode === 'ext') return sortAsc ? (a.item.e || '').localeCompare(b.item.e || '') : (b.item.e || '').localeCompare(a.item.e || '');
		if (sortMode === 'taille') return sortAsc ? (a.bytes - b.bytes) : (b.bytes - a.bytes);
		return 0;
	});

	renderSearchResults({
		totalFilesMatches,
		totalFoldersMatches: matchedFolders.size,
		folderList: searchFolders ? Array.from(matchedFolders.values()).slice(0, 500) : [],
		matchedFiles
	}, scope, rawName);
}

function setSortMode(mode, btn)
{
	sortMode = mode;
	document.querySelectorAll('.sort-btn[data-sort]').forEach(b => b.classList.remove('active'));
	btn.classList.add('active');
	applySortToAll();
	if (document.getElementById('search-results').style.display !== 'none') filterFiles();
}

function toggleSortDir()
{
	sortAsc = !sortAsc;
	document.getElementById('sortDirBtn').innerHTML = window.iconHtml(sortAsc ? 'arrowUp' : 'arrowDown', 'ui-icon-sm');
	applySortToAll();
	if (document.getElementById('search-results').style.display !== 'none') filterFiles();
}

function applySortToAll()
{
	document.querySelectorAll('.contenuDossier').forEach(container =>
	{
		sortFichiersInContainer(container);
	});
}

function sortFichiersInContainer(container)
{
	const fichiers = Array.from(container.querySelectorAll(':scope > .fichier'));
	if (fichiers.length < 2) return;
	fichiers.sort((a, b) =>
	{
		if (sortMode === 'nom')
		{
			const va = (a.dataset.n || '').toLowerCase();
			const vb = (b.dataset.n || '').toLowerCase();
			return sortAsc ? va.localeCompare(vb) : vb.localeCompare(va);
		}
		else if (sortMode === 'ext')
		{
			const va = (a.dataset.e || '').toLowerCase();
			const vb = (b.dataset.e || '').toLowerCase();
			return sortAsc ? va.localeCompare(vb) : vb.localeCompare(va);
		}
		else if (sortMode === 'taille')
		{
			const va = parseFloat(a.dataset.s || '0');
			const vb = parseFloat(b.dataset.s || '0');
			return sortAsc ? va - vb : vb - va;
		}
		return 0;
	});
	fichiers.forEach(f => f.parentElement.appendChild(f));
}

function afficherStats()
{
	let totalFichiers = 0;
	let totalDossiers = 0;
	let totalBytes = 0;
	for (const lignes of Object.values(window.DATA || {}))
	{
		if (!Array.isArray(lignes)) continue;
		const arbre = {};
		for (const item of lignes)
		{
			totalFichiers++;
			totalBytes += typeof item.s === 'number' ? item.s : toBytes(item.t, item.u);
			const parties = item.p ? item.p.split('/') : [];
			let noeud = arbre;
			for (const partie of parties)
			{
				if (!noeud[partie]) { noeud[partie] = {}; totalDossiers++; }
				noeud = noeud[partie];
			}
		}
	}
	const totalMo = totalBytes / (1024 * 1024);
	let tailleStr;
	if (totalMo < 1)               tailleStr = (totalBytes / 1024).toFixed(1) + ' Ko';
	else if (totalMo < 1024)       tailleStr = totalMo.toFixed(1) + ' Mo';
	else if (totalMo < 1024*1024)  tailleStr = (totalMo / 1024).toFixed(2) + ' Go';
	else                           tailleStr = (totalMo / (1024*1024)).toFixed(2) + ' To';
	document.getElementById('statFichiers').innerHTML = `${window.iconHtml('file', 'ui-icon-sm')} ${totalFichiers} fichiers`;
	document.getElementById('statDossiers').innerHTML = `${window.iconHtml('folder', 'ui-icon-sm')} ${totalDossiers} dossiers`;
	document.getElementById('statTaille').innerHTML   = `${window.iconHtml('floppy', 'ui-icon-sm')} ${tailleStr} total`;
}
