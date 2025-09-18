// loads the theme when page refreshes
let theme = getTheme();
if (theme === null) {
    enableTheme('light'); // CSS
} else {
    enableTheme(theme); // CSS
}


window.onload = function () {

    if (getTheme() === 'light') {
        if (typeof doc !== 'undefined') {
            doc.options({bgcolor: '#eeeeee', vpcolor: '#3f3ea0'});
        }

        let assig_imgs_light = document.querySelectorAll("img.assignment_image_light");
        let assig_imgs_dark = document.querySelectorAll("img.assignment_image_dark");
        let index = 0, length = assig_imgs_light.length;
        for (; index < length; index++) {
            assig_imgs_light[index].classList.remove("d-none");
            assig_imgs_light[index].classList.add("d-block");
        }
        index = 0, length = assig_imgs_dark.length;
        for (; index < length; index++) {
            assig_imgs_dark[index].classList.remove("d-block");
            assig_imgs_dark[index].classList.add("d-none");
        }
    } else {
        if (typeof doc !== 'undefined') {
            doc.options({bgcolor: '#000000', vpcolor: '#5755da'});
        }
        let assig_imgs_light = document.querySelectorAll("img.assignment_image_light");
        let assig_imgs_dark = document.querySelectorAll("img.assignment_image_dark");
        let index = 0, length = assig_imgs_light.length;
        for (; index < length; index++) {
            assig_imgs_light[index].classList.remove("d-block");
            assig_imgs_light[index].classList.add("d-none");
        }
        index = 0, length = assig_imgs_dark.length;
        for (; index < length; index++) {
            assig_imgs_dark[index].classList.remove("d-none");
            assig_imgs_dark[index].classList.add("d-block");
        }
    }

};



