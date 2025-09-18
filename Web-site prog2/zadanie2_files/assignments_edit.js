function assignments_edit(assignment_edit_btn, assig_number) {

    let save_btn = document.getElementById("assignment_save_btn_" + assig_number);
    let is_active_input = document.getElementById("assig_edit_is_active_" + assig_number);
    let is_published_input = document.getElementById("assig_edit_is_published_" + assig_number);
    let is_submission_open_input = document.getElementById("assig_edit_is_submission_open_" + assig_number);
    let publish_date_input = document.getElementById("assig_edit_publish_date_" + assig_number);
    let deadline_input = document.getElementById("assig_edit_deadline_" + assig_number);
    let action = false;

    // if savebtn disabled - then enable inputs and enable save btn
    if (save_btn.disabled === true) {
        save_btn.disabled = false;
        // enable inputs
        action = false;
    // if savebtn enabled - then disable inputs and disable save btn
    } else {
        save_btn.disabled = true;
        // disable inputs
        action = true;
    }

    document.querySelector('#' + is_active_input.id + ' input').disabled = action;
    document.querySelector('#' + is_published_input.id + ' input').disabled = action;
    document.querySelector('#' + is_submission_open_input.id + ' input').disabled = action;
    document.querySelector('#' + publish_date_input.id + ' input').disabled = action;
    document.querySelector('#' + deadline_input.id + ' input').disabled = action;

}
