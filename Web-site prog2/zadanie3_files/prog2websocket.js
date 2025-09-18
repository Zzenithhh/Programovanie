// Connection to server afte page reload


const Prog2Socket = new WebSocket(
    location.protocol == 'http:' ? 'ws://' + window.location.host + '/ws/' : 'wss://prog2.dev/ws/'
);


window.onload = function () {

    let prog2logout_btn = document.querySelector('.prog2logout_btn');
    if (prog2logout_btn !== null) {
        prog2logout_btn.onclick = function () {
            sessionStorage.clear()
        }
    }

};


Prog2Socket.onmessage = function (e) {
    var sub_not = document.querySelector('div.sub_notification');
    if (sub_not !== null) {
        sub_not.classList.remove("sub_notification_visited");
        sub_not.classList.remove("sub_notification_active");
    }
    sessionStorage.setItem('has_arrived', 'true')
    const data = JSON.parse(e.data);

    sessionStorage.setItem('new_submission', JSON.stringify(data.message["submission"]));
    sessionStorage.setItem('new_result', JSON.stringify(data.message["result"]));

    console.log("Websocket: notification has arrived.");

    // instant page update
    showTopBanner();
    showLastSubPoints();
    showLastSubGccStatusInDetail();
    showLastSubErrsInDetail();
    showLastSubWarnsInDetail();
    showLastSubPointsInDetail();
};

Prog2Socket.onopen = function (e) {
    console.log("Websocket connected");
}

Prog2Socket.onclose = function (e) {
    console.error("Websocket closed unexpectedly");
};


// show submission evaluated top notification banner
function showTopBanner() {

    // TOP NOTIFICATION BANNER
    var notification_container = document.querySelector('div.sub_notification');

    if (notification_container == null) {
        return;
    }
    if (notification_container.matches('.sub_notification_visited') ||
        notification_container.matches('.sub_notification_active')) {
        return;
    }

    var submission = JSON.parse(sessionStorage.getItem('new_submission'));

    // vyplnenie tela notifikacie
    var notification_payload = document.querySelector('div.notification_payload');
    if (notification_payload !== null) {
        var submission_detail_url = "/tester/" +
            submission["username"] +
            "/zadanie-" +
            submission["assignment"]["number"] +
            "/odovzdanie-id-" +
            submission["id"] +
            "/"
        notification_payload.innerHTML =
            "Zadanie č. " + submission["assignment"]["number"] +
            " (odovzdané " + submission["date_time"] +
            ") bolo vyhodnotené. " +
            "<a href=\"" + submission_detail_url + "\">Detail</a>";
    }
    // notification_container.style.margin = "0 0 1.2em 0";
    notification_container.style.display = "block";
    // notification_container.style['box-shadow'] = "1px 8px 25px 0px rgba(0, 0, 0, 0.40)";
    // notification_container.style['-webkit-box-shadow'] = "1px 8px 25px 0px rgba(0, 0, 0, 0.40)";
    // notification_container.style['-moz-box-shadow'] = "1px 8px 25px 0px rgba(0, 0, 0, 0.40)";
}


// show last submission's points in submission history
function showLastSubPoints() {

    var last_sub_points_span = document.querySelector('span.last_sub_points.last');
    if (last_sub_points_span == null) {
        return;
    }
    if (last_sub_points_span.innerHTML.endsWith("b")) {
        return;
    }

    var result = JSON.parse(sessionStorage.getItem('new_result'));
    last_sub_points_span.innerHTML = result["points_after_penalty"] + " b</span>";
}


// show last submission's gcc status in detail popover
function showLastSubGccStatusInDetail() {
    var result = JSON.parse(sessionStorage.getItem('new_result'));
    var gcc_status = document.querySelector('td.sub_history_popover_gcc_status.last');
    if (gcc_status) {
        if (result["build_pass"] == true) {
            gcc_status.innerHTML = "<span class=\"label label-success\">OK</span>"
        } else {
            gcc_status.innerHTML = "<span class=\"label label-error\">FAIL</span>"
        }
    }
}


// show last submission's error count in detail popover
function showLastSubErrsInDetail() {
    var result = JSON.parse(sessionStorage.getItem('new_result'));
    var gcc_err = document.querySelector('td.sub_history_popover_gcc_errors.last');
    if (gcc_err) {
        gcc_err.innerHTML = result["build_errors"];
    }
}


// show last submission's warning count in detail popover
function showLastSubWarnsInDetail() {
    var result = JSON.parse(sessionStorage.getItem('new_result'));
    var gcc_warn = document.querySelector('td.sub_history_popover_gcc_warns.last');
    if (gcc_warn) {
        gcc_warn.innerHTML = result["build_warnings"];
    }
}


// show last submission's points in detail popover
function showLastSubPointsInDetail() {
    var result = JSON.parse(sessionStorage.getItem('new_result'));
    var sub_points = document.querySelector('div.sub_history_popover_points.last');
    if (sub_points) {
        sub_points.innerHTML = "Získané body: <b>" + result["points_after_penalty"] + " b</b>";
    }
}


// close submission evaluated notification
function closeSubmissionNotification() {
    var x = document.querySelector('div.sub_notification');
    x.style.display = "none";

    Prog2Socket.send(JSON.stringify({
        "message": {
            "payload": "notification_close"
        }
    }));
}
