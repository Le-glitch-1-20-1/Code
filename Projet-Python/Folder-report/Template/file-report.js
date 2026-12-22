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
		navigator.clipboard.writeText(text).then(() => showToast('check', `${label} : ${text}`));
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

	function peuplerMenuExtensions()
	{
		const select = document.getElementById('searchExtension');
		const frag = document.createDocumentFragment();
		const uniqueLower = Array.from(new Set((EXTENSIONS || []).map(ext => (ext || '').toLowerCase()).filter(Boolean))).sort();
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

		div.dataset.n = item.n;
		div.dataset.e = extLower;
		div.dataset.t = item.t;
		div.dataset.u = item.u;
		div.title = 'Cliquer pour copier le nom';

		const upperIcon = hasUpper
			? `<span class="upper-ext-icon" title="Extension avec majuscule : .${rawExt}">${iconHtml('upperExt', 'ui-icon-sm')}</span>`
			: '';
		const badge = `<span class="ext-badge" data-ext="${extLower}">${extLower || '—'}</span>`;
		const pathHtml = fullPath ? `<span class="search-path" title="${fullPath}">${fullPath}</span>` : '';

		div.innerHTML =
			`<span class="nom">${item.n}</span>` +
			pathHtml +
			`<span class="copy-hint">${iconHtml('copy', 'ui-icon-sm')} copier</span>` +
			`<div class="infos">${upperIcon}${badge}<span class="taille">${item.t} ${item.u}</span></div>`;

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
		const entries = Object.entries(DATA);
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
			const arbre = construireArbre(lignes);
			content.appendChild(creerNoeud(arbre, label, true, ''));
			setLoadingState(true, `Chargement… ${index} / ${entries.length}`);
			requestAnimationFrame(rendreProchaine);
		}

		setLoadingState(true, 'Chargement en cours…');
		requestAnimationFrame(rendreProchaine);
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
		rendreTout();
	};

	document.addEventListener('DOMContentLoaded', () =>
	{
		if (Array.isArray(window.EXTENSIONS) && Object.keys(window.DATA || {}).length > 0)
		{
			window.initReport();
		}
	});
})();

let sortMode = 'nom';
let sortAsc = true;
let searchTimer = null;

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

function collapseAllTree()
{
	clearTimeout(searchTimer);
	const searchName = document.getElementById('searchName');
	const searchExt = document.getElementById('searchExtension');
	if (searchName) searchName.value = '';
	if (searchExt) searchExt.value = '';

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
	setLoadingState(false);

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
	if (toastIcon) toastIcon.innerHTML = window.iconHtml(iconName, 'ui-icon-sm');
	if (toastText) toastText.textContent = msg;
	toast.classList.add('show');
	setTimeout(() => toast.classList.remove('show'), 2500);
}

function scheduleFilterFiles()
{
	clearTimeout(searchTimer);
	const nameFilter = document.getElementById('searchName').value.trim().toLowerCase();
	const extFilter  = document.getElementById('searchExtension').value.toLowerCase();
	if (nameFilter || extFilter)
	{
		setLoadingState(true, 'Recherche en cours…');
	}
	searchTimer = setTimeout(filterFiles, 180);
}

function filterFiles()
{
	const nameFilter = document.getElementById('searchName').value.trim().toLowerCase();
	const scope = document.getElementById('searchScope').value;
	const extFilter  = document.getElementById('searchExtension').value.toLowerCase();
	const contentEl = document.getElementById('content');
	const resultsEl = document.getElementById('search-results');
	const countEl = document.getElementById('statVisibles');

	if (!nameFilter && !extFilter)
	{
		resultsEl.style.display = 'none';
		resultsEl.innerHTML = '';
		contentEl.style.display = '';
		countEl.style.display = 'none';
		setLoadingState(false);
		return;
	}

	const searchFolders = scope === 'both' || scope === 'folder';
	const searchFiles = scope === 'both' || scope === 'file';

	const matchedFolders = new Map();
	const matchedFiles = [];
	let totalFilesMatches = 0;

	for (const [rootLabel, lignes] of Object.entries(DATA || {}))
	{
		for (const item of lignes)
		{
			const rawExt = item.e || '';
			const extLower = rawExt.toLowerCase();
			const matchExt = extFilter === ''
				? true
				: extFilter === '__noext__'
				? extLower === ''
				: extLower === extFilter;

			if (searchFolders && nameFilter)
			{
				const parts = item.p ? item.p.split('/') : [];
				let acc = rootLabel;
				for (const part of parts)
				{
					const folderPath = acc ? `${acc}/${part}` : part;
					if (part.toLowerCase().includes(nameFilter) && !matchedFolders.has(folderPath))
					{
						matchedFolders.set(folderPath, { label: part, path: folderPath });
					}
					acc = folderPath;
				}
			}

			const nomLower = (item.n || '').toLowerCase();
			const matchNom = !nameFilter || nomLower.includes(nameFilter);

			if (searchFiles && matchNom && matchExt)
			{
				totalFilesMatches++;
				if (matchedFiles.length < MAX_SEARCH_RESULTS)
				{
					const fullPath = item.p ? `${rootLabel}/${item.p}` : rootLabel;
					matchedFiles.push({ item, fullPath });
				}
			}
		}
	}

	matchedFiles.sort((a, b) =>
	{
		if (sortMode === 'nom')
		{
			const va = (a.item.n || '').toLowerCase();
			const vb = (b.item.n || '').toLowerCase();
			return sortAsc ? va.localeCompare(vb) : vb.localeCompare(va);
		}
		if (sortMode === 'ext')
		{
			const va = (a.item.e || '').toLowerCase();
			const vb = (b.item.e || '').toLowerCase();
			return sortAsc ? va.localeCompare(vb) : vb.localeCompare(va);
		}
		if (sortMode === 'taille')
		{
			const va = toMo(a.item.t, a.item.u);
			const vb = toMo(b.item.t, b.item.u);
			return sortAsc ? va - vb : vb - va;
		}
		return 0;
	});

	const folderList = searchFolders ? Array.from(matchedFolders.values()).slice(0, MAX_SEARCH_RESULTS) : [];
	const frag = document.createDocumentFragment();

	const header = document.createElement('div');
	header.className = 'search-results-header';
	const truncatedNote = totalFilesMatches > MAX_SEARCH_RESULTS
		? ` (affichage limité aux ${MAX_SEARCH_RESULTS} premiers fichiers)`
		: '';
	const partsSummary = [];
	if (searchFiles) partsSummary.push(`<strong>${totalFilesMatches}</strong> fichier(s)`);
	if (searchFolders && nameFilter) partsSummary.push(`<strong>${matchedFolders.size}</strong> dossier(s)`);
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
				`<span>${f.label}</span>` +
				`<span class="dossier-actions"><span class="dossier-count">${f.path}</span></span>`;
			row.querySelector('.dossier-actions').appendChild(createCopyPathButton(f.path));
			row.addEventListener('click', () =>
			{
				window.copyText(f.path, 'Chemin copié');
			});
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
				? `<span class="upper-ext-icon" title="Extension avec majuscule : .${rawExt}">${window.iconHtml('upperExt', 'ui-icon-sm')}</span>`
				: '';
			const badge = `<span class="ext-badge" data-ext="${extLower}">${extLower || '—'}</span>`;
			const fileFullPath = `${fullPath}/${item.n}${rawExt ? '.' + rawExt : ''}`;
			div.innerHTML =
				`<span class="nom">${item.n}</span>` +
				`<span class="search-path" title="${fullPath}">${fullPath}</span>` +
				`<span class="copy-hint">${window.iconHtml('copy', 'ui-icon-sm')} copier</span>` +
				`<div class="infos">${upperIcon}${badge}<span class="taille">${item.t} ${item.u}</span></div>`;
			div.querySelector('.infos').prepend(createCopyPathButton(fileFullPath));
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
	setLoadingState(false);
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
			const va = toMo(a.dataset.t, a.dataset.u);
			const vb = toMo(b.dataset.t, b.dataset.u);
			return sortAsc ? va - vb : vb - va;
		}
		return 0;
	});
	fichiers.forEach(f => f.parentElement.appendChild(f));
}

function toMo(val, unite)
{
	const n = parseFloat((val || '0').replace(',', '.'));
	switch ((unite || '').toLowerCase())
	{
		case 'o':  return n / (1024 * 1024);
		case 'ko': return n / 1024;
		case 'mo': return n;
		case 'go': return n * 1024;
		case 'to': return n * 1024 * 1024;
		default:   return n;
	}
}

function afficherStats()
{
	let totalFichiers = 0;
	let totalDossiers = 0;
	let totalMo = 0;
	for (const lignes of Object.values(DATA))
	{
		const arbre = {};
		for (const item of lignes)
		{
			totalFichiers++;
			totalMo += toMo(item.t, item.u);
			const parties = item.p ? item.p.split('/') : [];
			let noeud = arbre;
			for (const partie of parties)
			{
				if (!noeud[partie]) { noeud[partie] = {}; totalDossiers++; }
				noeud = noeud[partie];
			}
		}
	}
	let tailleStr;
	if (totalMo < 1)				tailleStr = (totalMo * 1024).toFixed(1) + ' Ko';
	else if (totalMo < 1024)		tailleStr = totalMo.toFixed(1) + ' Mo';
	else if (totalMo < 1024*1024)	tailleStr = (totalMo / 1024).toFixed(2) + ' Go';
	else							tailleStr = (totalMo / (1024*1024)).toFixed(2) + ' To';
	document.getElementById('statFichiers').innerHTML = `${window.iconHtml('file', 'ui-icon-sm')} ${totalFichiers} fichiers`;
	document.getElementById('statDossiers').innerHTML = `${window.iconHtml('folder', 'ui-icon-sm')} ${totalDossiers} dossiers`;
	document.getElementById('statTaille').innerHTML   = `${window.iconHtml('floppy', 'ui-icon-sm')} ${tailleStr} total`;
}
