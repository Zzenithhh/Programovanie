function left_panel_close() {
  let left_panel = document.getElementsByClassName("prog2assignment_left_panel").item(0);
  let right_panel = document.getElementsByClassName("prog2assignment_right_panel").item(0);
  let btn_close_icon_shown = document.getElementsByClassName("btn_left_panel_close_icon_shown").item(0);
  let btn_close_container_hidden = document.getElementsByClassName("btn_left_panel_close_container").item(0);



  if (left_panel.style.display === "none") { // ukazat lavy panel
    btn_close_container_hidden.style.display = "none";
    left_panel.style.display = "block";
    btn_close_icon_shown.style.display = "block";
    right_panel.classList.remove("col-12");
    right_panel.classList.add("col-8");
    localStorage.setItem("prog2_left_panel_visible", "true");
  } else { // zavriet lavy panel
    btn_close_container_hidden.style.display = "block";
    left_panel.style.display = "none";
    btn_close_icon_shown.style.display = "none";
    right_panel.classList.remove("col-8");
    right_panel.classList.add("col-12");
    localStorage.setItem("prog2_left_panel_visible", "false");
  }
}