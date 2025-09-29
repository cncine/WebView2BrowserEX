const messageHandler = event => {
    var message = event.data.message;
    var args = event.data.args;
    switch (message) {
        case commands.MG_MENU_CLOSE:
            document.querySelector("#dropdown-wrapper-effect").style.visibility = "hidden";
            break;
    }
}

function navigateToBrowserPage(path) {
    const navMessage = {
        message: commands.MG_NAVIGATE,
        args: {
            uri: `browser://${path}`
        }
    };

    window.chrome.webview.postMessage(navMessage);
}

function checkParent(parent, child) {
    if (parent.contains(child))
        return true;
        return false;
}

// Add listener for the options menu entries
function addItemsListeners() {

    // Close dropdown when item is selected
    (() => {
        const effect_button = document.querySelector("#item-effect");
        const effect_group = document.querySelector("#dropdown-wrapper-effect");
        const main_menu = document.querySelector("#dropdown-wrapper");
        
        main_menu.addEventListener("mousemove", function(e) {
            if (checkParent(effect_button, e.target)) {
                effect_group.style.visibility = "visible";
                return;
            }
            if (e.target != main_menu) {
                effect_group.style.visibility = "hidden";
            }
        });
        document.body.addEventListener("click", function(e) {
            if (e.target == this) {
                const closeMessage = {
                    message: commands.MG_OPTION_SELECTED,
                    args: {}
                };
                window.chrome.webview.postMessage(closeMessage);
            }
        });

        const dropdownItems = Array.from(document.getElementsByClassName('dropdown-item'));
        dropdownItems.map(item => {
            item.addEventListener('click', function(e) {
                const closeMessage = {
                    message: commands.MG_OPTION_SELECTED,
                    args: {}
                };
                window.chrome.webview.postMessage(closeMessage);
            });

            // Navigate to browser page
            let entry = item.id.split('-')[1];
            switch (entry) {
                case 'settings':
                case 'history':
                case 'favorites':
                    item.addEventListener('click', function(e) {
                        window.$action_entry = entry;
                        window.$bc_xsc && $bc_xsc.postMessage(['CreateNewTab', "about:blank", entry]);
                    });
                    break;
                case 'rezoom':
                    item.addEventListener('click', function(e) {
                        window.chrome.webview.postMessage({
                            message: commands.MG_RESET_ZOOM,
                            args: {}
                        });
                    });
                    break;
                case 'invert':
                case 'old':
                case 'gray':
                case 'nom':
                    item.addEventListener('click', function(e) {
                        window.chrome.webview.postMessage({
                            message: commands.MG_EFFECT,
                            args: {type: entry}
                        });
                    });
                    break;
                case 'qrcode':
                    item.addEventListener('click', function(e) {
                        window.$bc_xsc && $bc_xsc.postMessage(['QRWindow']);
                    });
                    break;
            }
        });
    })();
}

function init() {
    window.chrome.webview.addEventListener('message', messageHandler);
    addItemsListeners();
    const bc = new BroadcastChannel('bc_xsc');
    window.$bc_xsc = bc;
    bc.onmessage = function (event) {
        if (Array.isArray(event.data) && event.data[0] == "CanCover") {
            navigateToBrowserPage(window.$action_entry);
        }
    }
}

init();
