(function ()
{
	'use strict';

	const ICONS = {
		folder: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M5 4h4l3 3h7a2 2 0 0 1 2 2v8a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-11a2 2 0 0 1 2 -2"/></svg>`,
		folderOpen: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M5 19l2.757 -7.351a1 1 0 0 1 .936 -.649h12.307a1 1 0 0 1 .986 1.164l-.996 5.211a2 2 0 0 1 -1.964 1.625h-14.026a2 2 0 0 1 -2 -2v-11a2 2 0 0 1 2 -2h4l3 3h7a2 2 0 0 1 2 2v2"/></svg>`,
		chevron: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M6 6v6a3 3 0 0 0 3 3h10l-4 -4m0 8l4 -4"/></svg>`,
		sun: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M14.828 14.828a4 4 0 1 0 -5.656 -5.656a4 4 0 0 0 5.656 5.656"/><path d="M6.343 17.657l-1.414 1.414"/><path d="M6.343 6.343l-1.414 -1.414"/><path d="M17.657 6.343l1.414 -1.414"/><path d="M17.657 17.657l1.414 1.414"/><path d="M4 12h-2"/><path d="M12 4v-2"/><path d="M20 12h2"/><path d="M12 20v2"/></svg>`,
		moon: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M12 3c.132 0 .263 0 .393 0a7.5 7.5 0 0 0 7.92 12.446a9 9 0 1 1 -8.313 -12.454l0 .008"/></svg>`,
		sidebar: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M4 6a2 2 0 0 1 2 -2h12a2 2 0 0 1 2 2v12a2 2 0 0 1 -2 2h-12a2 2 0 0 1 -2 -2l0 -12"/><path d="M9 4v16"/><path d="M15 10l-2 2l2 2"/></svg>`,
		file: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M14 3v4a1 1 0 0 0 1 1h4"/><path d="M17 21h-10a2 2 0 0 1 -2 -2v-14a2 2 0 0 1 2 -2h7l5 5v11a2 2 0 0 1 -2 2"/></svg>`,
		floppy: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M6 4h10l4 4v10a2 2 0 0 1 -2 2h-12a2 2 0 0 1 -2 -2v-12a2 2 0 0 1 2 -2"/><path d="M10 14a2 2 0 1 0 4 0a2 2 0 1 0 -4 0"/><path d="M14 4l0 4l-6 0l0 -4"/></svg>`,
		imac: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path d="M3 4a1 1 0 0 1 1 -1h16a1 1 0 0 1 1 1v12a1 1 0 0 1 -1 1h-16a1 1 0 0 1 -1 -1v-12"/><path d="M3 13h18"/><path d="M8 21h8"/><path d="M10 17l-.5 4"/><path d="M14 17l.5 4"/></svg>`,
		hourglass: `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round" class="icon icon-tabler hourglass-anim"><path stroke="none" d="M0 0h24v24H0z" fill="none"/><path class="sand-high" d="M6.5 7h11"/><path class="sand-low" d="M6.5 17h11"/><path d="M6 20v-2a6 6 0 1 1 12 0v2a1 1 0 0 1 -1 1h-10a1 1 0 0 1 -1 -1"/><path d="M6 4v2a6 6 0 1 0 12 0v-2a1 1 0 0 0 -1 -1h-10a1 1 0 0 0 -1 1"/></svg>`,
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

	function initStaticIcons()
	{
		const titleIcon = document.getElementById('titleIcon');
		const searchIcon = document.getElementById('searchIcon');
		const loadingIcon = document.getElementById('loadingIcon');
		const expandBtn = document.getElementById('expandAllBtn');
		const collapseBtn = document.getElementById('collapseAllBtn');
		const sortDirBtn = document.getElementById('sortDirBtn');

		if (titleIcon) titleIcon.innerHTML = iconHtml('folder');
		if (searchIcon) searchIcon.innerHTML = iconHtml('search', 'ui-icon-sm');
		if (loadingIcon) loadingIcon.innerHTML = iconHtml('hourglass');
		if (expandBtn) expandBtn.innerHTML = iconHtml('sidebar', 'ui-icon-sm') + ' Tout ouvrir';
		if (collapseBtn) collapseBtn.innerHTML = iconHtml('sidebar', 'ui-icon-sm ctrl-icon-collapse') + ' Tout fermer';
		if (sortDirBtn) sortDirBtn.innerHTML = iconHtml('arrowUp', 'ui-icon-sm');
	}

	function peuplerMenuExtensions()
	{
		const select = document.getElementById('searchExtension');
		const frag = document.createDocumentFragment();
		EXTENSIONS.forEach(ext =>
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

	function creerFichier(item)
	{
		const div = document.createElement('div');
		div.className = 'fichier';
		div.dataset.n = item.n;
		div.dataset.e = item.e;
		div.dataset.t = item.t;
		div.dataset.u = item.u;
		div.title = 'Cliquer pour copier le nom';
		const badge = `<span class="ext-badge" data-ext="${item.e}">${item.e || '—'}</span>`;
		div.innerHTML =
			`<span class="nom">${item.n}</span>` +
			`<span class="copy-hint">${iconHtml('copy', 'ui-icon-sm')} copier</span>` +
			`<div class="infos">${badge}<span class="taille">${item.t} ${item.u}</span></div>`;
		div.addEventListener('click', () =>
		{
			const nom = (item.n || '') + (item.e ? '.' + item.e : '');
			navigator.clipboard.writeText(nom).then(() => showToast('check', 'Nom copié : ' + nom));
		});
		return div;
	}

	function creerNoeud(arbre, label, isRoot = false)
	{
		const fragment = document.createDocumentFragment();
		const divDossier = document.createElement('div');
		divDossier.className = 'dossier';
		divDossier.dataset.kind = isRoot ? 'root' : 'folder';

		const chevronSpan = document.createElement('span');
		chevronSpan.className = 'dossier-chevron';
		chevronSpan.innerHTML = iconHtml('chevron', 'ui-icon-sm');

		const iconSpan = document.createElement('span');
		iconSpan.className = 'dossier-icon';
		iconSpan.innerHTML = isRoot ? iconHtml('imac') : iconHtml('folder');

		const labelSpan = document.createElement('span');
		labelSpan.textContent = label;

		divDossier.appendChild(chevronSpan);
		divDossier.appendChild(iconSpan);
		divDossier.appendChild(labelSpan);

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
				frag.appendChild(creerNoeud(sous, nom, false));
			}
			divContenu.appendChild(frag);
			const nb = divContenu.querySelectorAll(':scope > .fichier').length;
			if (nb > 0 && !divDossier.querySelector('.dossier-count'))
			{
				const badge = document.createElement('span');
				badge.className = 'dossier-count';
				badge.textContent = nb + (nb > 1 ? ' fichiers' : ' fichier');
				divDossier.appendChild(badge);
			}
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
		const loader = document.getElementById('loading-indicator');
		const loaderText = document.getElementById('loadingText');

		function rendreProchaine()
		{
			if (index >= entries.length)
			{
				if (loader) loader.remove();
				if (typeof afficherStats === 'function') afficherStats();
				return;
			}
			const [label, lignes] = entries[index++];
			const arbre = construireArbre(lignes);
			content.appendChild(creerNoeud(arbre, label, true));
			if (loaderText) loaderText.textContent = `Chargement… ${index} / ${entries.length}`;
			requestAnimationFrame(rendreProchaine);
		}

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

function expandAll()
{
	document.querySelectorAll('.contenuDossier').forEach(c => c.classList.add('visible'));
	document.querySelectorAll('.dossier').forEach(d =>
	{
		d.classList.add('expanded');
		syncFolderIcon(d, true);
	});
}

function collapseAll()
{
	document.querySelectorAll('.contenuDossier').forEach(c => c.classList.remove('visible'));
	document.querySelectorAll('.dossier').forEach(d =>
	{
		d.classList.remove('expanded');
		syncFolderIcon(d, false);
	});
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

function filterFiles()
{
	const nameFilter = document.getElementById('searchName').value.toLowerCase();
	const extFilter  = document.getElementById('searchExtension').value.toLowerCase();
	let visibles = 0;
	let total = 0;
	document.querySelectorAll('.fichier').forEach(fichier =>
	{
		const nom = (fichier.dataset.n || '').toLowerCase();
		const ext = (fichier.dataset.e || '').toLowerCase();
		const matchNom = nom.includes(nameFilter);
		const matchExt = extFilter === ''
			? true
			: extFilter === '__noext__'
			? ext === ''
			: ext === extFilter;
		const show = matchNom && matchExt;
		fichier.style.display = show ? '' : 'none';
		if (show) visibles++;
		total++;
	});
	const countEl = document.getElementById('statVisibles');
	if (nameFilter || extFilter)
	{
		countEl.innerHTML = `${window.iconHtml('search', 'ui-icon-sm')} ${visibles} / ${total} fichiers affichés`;
		countEl.style.display = '';
	}
	else
	{
		countEl.style.display = 'none';
	}
}

function setSortMode(mode, btn)
{
	sortMode = mode;
	document.querySelectorAll('.sort-btn[data-sort]').forEach(b => b.classList.remove('active'));
	btn.classList.add('active');
	applySortToAll();
}

function toggleSortDir()
{
	sortAsc = !sortAsc;
	document.getElementById('sortDirBtn').innerHTML = window.iconHtml(sortAsc ? 'arrowUp' : 'arrowDown', 'ui-icon-sm');
	applySortToAll();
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
