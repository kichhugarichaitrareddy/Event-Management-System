# Event Management System – Web Prototype

A responsive browser-based interface for the Advanced Data Structures PBL.

## Features
- Dashboard statistics for events, registrations, available seats and VIP registrations
- Create events with unique IDs and capacity limits
- Register participants as Standard or VIP
- VIP registration includes a welcome drink and front-row seat reservation
- Registration history and search
- Browser localStorage persistence (data stays in the same browser on the same device)
- Responsive layout for desktop and mobile

## Run locally
Open `index.html` in a modern browser. No installation or backend server is required.

## Deploy on GitHub Pages
1. Create a GitHub repository, for example `event-management-system`.
2. Upload `index.html` and this `README.md` to the repository root.
3. Open **Settings → Pages**.
4. Under **Build and deployment**, select **Deploy from a branch**.
5. Select branch **main** and folder **/(root)**, then click **Save**.
6. Wait for GitHub Pages to publish the site. Your public website link will appear in the Pages section.

## Important project note
This is the web-interface prototype. Its Standard/VIP behaviour is implemented as JavaScript callback functions and selected through a callback dispatcher so the interaction can run in a static browser-hosted site. The original C implementation in the PBL report demonstrates C function pointers and callbacks. GitHub Pages hosts static websites; it does not compile or execute a C program on the server.

## Data storage
The prototype uses the browser's `localStorage`. Data is stored in the browser on the device where it is used; it is not a shared online database. Clearing browser storage or using another browser/device will not carry the data across.
