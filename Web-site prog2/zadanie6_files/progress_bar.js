document.addEventListener('DOMContentLoaded', function () {
// Select the elements
    const progress_bar = document.querySelector('.progress-bar-points-fill-smooth');
    const progress_text = document.querySelector('.progress-bar-points-fill-smooth span');

    // Using typeof and null comparison together (checks for both undefined and null)
    if (progress_bar == null) {
        return;
    }

// Get the parent container's width to calculate percentages
    const parentWidth = progress_bar.parentElement.clientWidth;

// Create a ResizeObserver
    const resizeObserver = new ResizeObserver(entries => {
        for (const entry of entries) {
            const widthInPixels = entry.contentRect.width;
            const widthPercentage = (widthInPixels / parentWidth) * 100;

            // Change text color based on width
            if (widthPercentage >= 85) {
                progress_text.style.left = '100%';
                progress_text.style.transform = 'translateX(-60px)';
                progress_text.style.color = '#96e596';
            }
        }
    });

// Start observing the element
    resizeObserver.observe(progress_bar);

// Update calculations if the window resizes
    window.addEventListener('resize', () => {
        const newParentWidth = progress_bar.parentElement.clientWidth;
        if (newParentWidth !== parentWidth) {
            // Force a recalculation by disconnecting and reconnecting the observer
            resizeObserver.disconnect();
            resizeObserver.observe(progress_bar);
        }
    });

});


