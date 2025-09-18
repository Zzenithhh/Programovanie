let dark_mode_switches = document.querySelectorAll(".prog2_dark_mode_switch");

for (darkModeSwitch of dark_mode_switches) {
    // switching the theme
    darkModeSwitch.onclick = function () {
        let newTheme;
        let oldTheme = getTheme();
        if (oldTheme == 'light') {
            newTheme = 'dark';
            let all_switches = document.querySelectorAll(".prog2_dark_mode_switch");
            for (dSwitch of all_switches){
                dSwitch.checked = true;
            }
        } else {
            newTheme = 'light';
            let all_switches = document.querySelectorAll(".prog2_dark_mode_switch");
            for (dSwitch of all_switches){
                dSwitch.checked = false;
            }
        }
        switchTheme(newTheme); // localStorage
        enableTheme(newTheme); // CSS
        disableTheme(oldTheme); // CSS

        if (newTheme === 'light') {
            let assig_imgs_light = document.querySelectorAll("img.assignment_image_light");
            let assig_imgs_dark = document.querySelectorAll("img.assignment_image_dark");
            let index = 0, length = assig_imgs_light.length;
            // activate light theme assignment images
            for (; index < length; index++) {
                assig_imgs_light[index].classList.remove("d-none");
                assig_imgs_light[index].classList.add("d-block");
            }
            index = 0, length = assig_imgs_dark.length;
            // deactivate dark theme assignment images
            for (; index < length; index++) {
                assig_imgs_dark[index].classList.remove("d-block");
                assig_imgs_dark[index].classList.add("d-none");
            }

            if (typeof doc !== 'undefined') {
                doc.options({bgcolor: '#eeeeee', vpcolor: '#3f3ea0'});
            }
        } else {
            let assig_imgs_light = document.querySelectorAll("img.assignment_image_light");
            let assig_imgs_dark = document.querySelectorAll("img.assignment_image_dark");
            let index = 0, length = assig_imgs_light.length;
            // deactivate light theme assignment images
            for (; index < length; index++) {
                assig_imgs_light[index].classList.remove("d-block");
                assig_imgs_light[index].classList.add("d-none");
            }
            index = 0, length = assig_imgs_dark.length;
            // activate dark theme assignment images
            for (; index < length; index++) {
                assig_imgs_dark[index].classList.remove("d-none");
                assig_imgs_dark[index].classList.add("d-block");
            }
            if (typeof doc !== 'undefined') {
                doc.options({bgcolor: '#000000', vpcolor: '#5755da'});
            }
        }
    };

}









