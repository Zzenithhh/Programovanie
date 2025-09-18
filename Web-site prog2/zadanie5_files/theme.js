// Function to insert a new script element to head with url and id
function loadJS(url, id) {
    let script = document.createElement('script');
    script.src = url;
    script.id = id;
    document.getElementsByTagName('head')[0].appendChild(script);
}

// Function to insert a new link element to head with url and id
function loadCSS(url, id) {
    let css = document.createElement('link');
    css.type = 'text/css';
    css.rel = 'stylesheet';
    css.href = url;
    css.id = id;
    document.getElementsByTagName('head')[0].appendChild(css);
}

// Function to remove element with id
function unloadElementById(id) {
    let script = document.querySelector('#' + id);
    script.parentNode.removeChild(script);
}

// Function to enable theme by loading CSS assets to <head>
function enableTheme(theme) {
    // CSS
    loadCSS('/static/tester/css/' + theme + '/admin_' + theme + '.css', 'prog2_css_'+theme+'_admin');
    loadCSS('/static/tester/css/' + theme + '/assig_spec_' + theme + '.css', 'prog2_css_'+theme+'_assig_spec');
    loadCSS('/static/tester/css/' + theme + '/diffchecker_' + theme + '.css', 'prog2_css_'+theme+'_diffchecker');
    loadCSS('/static/tester/css/' + theme + '/eval_report_' + theme + '.css', 'prog2_css_'+theme+'_eval_report');
    loadCSS('/static/tester/css/' + theme + '/main_' + theme + '.css', 'prog2_css_'+theme+'_main');
    loadCSS('/static/tester/css/' + theme + '/prism_' + theme + '.css', 'prog2_css_'+theme+'_prism');
    loadCSS('/static/tester/css/' + theme + '/mergely_' + theme + '.css', 'prog2_css_'+theme+'_mergely');
}

// Function to disable theme by removing CSS assets from <head>
function disableTheme(theme) {
    // CSS
    unloadElementById('prog2_css_'+theme+'_admin');
    unloadElementById('prog2_css_'+theme+'_assig_spec');
    unloadElementById('prog2_css_'+theme+'_diffchecker');
    unloadElementById('prog2_css_'+theme+'_eval_report');
    unloadElementById('prog2_css_'+theme+'_main');
    unloadElementById('prog2_css_'+theme+'_prism');
    unloadElementById('prog2_css_'+theme+'_mergely');
}

// Function to store current theme in localStorage
function switchTheme(theme) {
    window.localStorage.setItem('prog2_theme', theme);
}

// Function to get the current theme based on localStoarge item
function getTheme() {
    let theme = window.localStorage.getItem('prog2_theme');
    if (theme === null) {
        return 'light'; // default if theme is not set
    } else {
        return theme;
    }
}




