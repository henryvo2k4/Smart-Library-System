#ifndef WEB_FULL_H
#define WEB_FULL_H

// HTML giao diện đầy đủ (không cần chia nhỏ)
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Smart Library System</title>
    <style>
        /* CSS CHUNG */
        body {
            font-family: 'Arial', sans-serif;
            background-color: #f4f4f9;
            color: #333;
            margin: 0;
            padding: 20px;
        }
        .container {
            max-width: 900px;
            margin: 0 auto;
            background-color: #fff;
            padding: 30px;
            border-radius: 8px;
            box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1);
        }
        h1 {
            color: #4a6fa5;
            text-align: center;
            margin-bottom: 20px;
        }
        .role-selection {
            display: flex;
            justify-content: space-around;
            margin-bottom: 30px;
        }
        .role-button {
            padding: 15px 30px;
            border: none;
            border-radius: 5px;
            cursor: pointer;
            font-size: 1.1em;
            transition: background-color 0.3s, transform 0.2s;
        }
        .manager-btn {
            background-color: #5cb85c;
            color: white;
        }
        .seeker-btn {
            background-color: #0275d8;
            color: white;
        }
        .role-button:hover {
            transform: translateY(-2px);
            opacity: 0.9;
        }
        .section {
            border: 1px solid #ddd;
            padding: 20px;
            margin-top: 20px;
            border-radius: 6px;
            display: none; 
        }
        .section h2 {
            color: #4a6fa5;
            border-bottom: 2px solid #4a6fa5;
            padding-bottom: 10px;
            margin-top: 0;
        }
        label {
            display: block;
            margin-top: 10px;
            font-weight: bold;
        }
        
        /* CÁC TRƯỜNG INPUT VÀ SELECT */
        input[type="text"], input[type="number"], input[type="password"], select {
            width: 100%;
            padding: 10px;
            margin-top: 5px;
            border: 1px solid #ccc;
            border-radius: 4px;
            box-sizing: border-box;
        }
        
        /* CSS ĐẶC BIỆT CHO SELECT BOX (Thanh cuộn) */
        select {
            -webkit-appearance: none;
            -moz-appearance: none;
            appearance: none;
            
            background-color: #fff;
            background-image: url('data:image/svg+xml;charset=US-ASCII,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20width%3D%22292.4%22%20height%3D%22292.4%22%3E%3Cpath%20fill%3D%22%234a6fa5%22%20d%3D%22M287%20197.4l-143.1-143c-3.7-3.6-7.8-5.4-12.3-5.4s-8.6%201.8-12.3%205.4L5.4%20197.4c-7.3%207.3-7.3%2019%200%2026.3%203.6%203.6%208.2%205.4%2013.1%205.4s9.5-1.8%2013.1-5.4l117-117.4%20117%20117.4c3.6%203.6%208.2%205.4%2013.1%205.4s9.5-1.8%2013.1-5.4c7.3-7.3%207.3-19%200-26.3z%22%2F%3E%3C%2Fsvg%3E');
            background-repeat: no-repeat, repeat;
            background-position: right 10px top 50%, 0 0;
            background-size: 10px auto, 100%;
            cursor: pointer;
            padding-right: 30px;
            font-size: 1em;
            color: #333;
        }

        .shelf-location {
            display: flex;
            gap: 20px;
        }
        .shelf-location > div {
            flex-grow: 1;
        }
        button[type="submit"] {
            background-color: #f0ad4e;
            color: white;
            padding: 10px 15px;
            border: none;
            border-radius: 4px;
            cursor: pointer;
            margin-top: 15px;
            font-size: 1em;
            width: 100%;
        }
        button[type="submit"]:hover {
            background-color: #ec971f;
        }
        .book-list {
            margin-top: 20px;
            padding: 10px;
            border: 1px solid #ddd;
            border-radius: 4px;
            background-color: #f9f9f9;
        }
        .book-item {
            padding: 8px 0;
            border-bottom: 1px dashed #eee;
            display: flex;
            justify-content: space-between;
        }
        .book-item:last-child {
            border-bottom: none;
        }
        .book-name {
            font-weight: bold;
            color: #4a6fa5; 
        }
        .book-count {
            font-weight: bold;
            color: #d9534f;
            align-self: center;
        }
        .active {
            display: block; 
        }
        #manager-book-info {
            padding: 10px;
            border: 1px dashed #ddd;
            background-color: #f0f8ff;
            margin-bottom: 15px;
            border-radius: 4px;
            display: none;
        }
        #manager-book-info span {
            font-weight: bold;
            color: #4a6fa5;
        }
        #new-book-name-group {
            display: none;
        }
        
        /* CSS CHO MODAL/POPUP CHUNG */
        .modal {
            display: none; 
            position: fixed; 
            z-index: 100; 
            left: 0;
            top: 0;
            width: 100%;
            height: 100%;
            overflow: auto;
            background-color: rgba(0,0,0,0.4); 
        }
        .modal-content {
            background-color: #fefefe;
            margin: 15% auto; 
            padding: 20px;
            border: 1px solid #888;
            width: 80%; 
            max-width: 400px;
            border-radius: 8px;
            text-align: center;
            box-shadow: 0 5px 15px rgba(0,0,0,0.3);
        }
        .modal-content h3 {
            color: #4a6fa5;
            padding-bottom: 10px;
        }
        .modal-content p {
            font-size: 1.1em;
            margin: 20px 0;
            white-space: pre-wrap;
        }
        
        /* Chỉnh sửa Modal Actions để đảm bảo chiều rộng bằng nhau */
        .modal-actions {
            display: flex;
            justify-content: space-between; 
            gap: 10px; 
            margin-top: 15px;
        }
        .modal-actions button {
            padding: 10px 10px;
            flex: 1 1 50%; 
            border: none;
            border-radius: 4px;
            cursor: pointer;
            font-weight: bold;
            font-size: 0.95em; 
            min-width: 100px; 
        }
        #confirm-borrow {
            background-color: #5cb85c; 
            color: white;
        }
        #cancel-borrow {
            background-color: #f0ad4e; 
            color: white;
        }
        
        /* Style cho nút OK trong Generic Alert và Login button */
        #manager-password-modal button,
        #generic-alert-modal button { 
            width: 100%;
            margin-top: 15px;
        }
        #login-btn, #alert-ok-btn {
            background-color: #0275d8;
            color: white;
        }
        .success-color {
            color: #5cb85c;
        }
        .error-color {
            color: #d9534f;
        }
        .info-color {
            color: #f0ad4e;
        }
    </style>
</head>
<body>

    <div class="container">
        <h1>Smart Library System 📚</h1>
        <p style="text-align: center; font-style: italic; color: #666;">Select your role to proceed.</p>

        <div class="role-selection">
            <button class="role-button manager-btn" onclick="openPasswordModal()">Library Manager</button>
            <button class="role-button seeker-btn" onclick="showSection('seeker')">Book Seeker</button>
        </div>

        <hr>

        <div class="book-list">
            <h2>Current Book Stock 📖</h2>
            <div id="stock-display">
                <p style="text-align: center; color: #888;">No books currently in stock. Manager needs to set up.</p>
            </div>
        </div>

        <hr>

        <div id="manager-section" class="section">
            <h2>Library Manager: Manage Book Stock</h2>
            <form id="manager-form">
                
                <label for="book-select">Select Book Category to Update/Delete:</label>
                <select id="book-select" onchange="updateManagerForm()">
                    <option value="" disabled selected>-- Select a book or Add new book --</option>
                    <option value="NEW_BOOK">➡️ Add new book</option>
                    </select>

                <div id="new-book-name-group">
                    <label for="new-book-name">New Book Category Name:</label>
                    <input type="text" id="new-book-name" name="new-book-name" placeholder="e.g., Poetry, Philosophy">
                </div>
                
                <div id="manager-book-info">
                    Current Quantity: <span id="current-count"></span> | 
                    Current Location: Row <span id="current-row"></span>, Col <span id="current-col"></span>
                </div>

                <hr>
                
                <h3>Update Values (Leave blank to keep current data)</h3>

                <label for="book-count">New Total Number of Copies (Set to 0 to DELETE):</label>
                <input type="number" id="book-count" name="book-count" min="0" placeholder="Enter new count (or leave blank)">

                <div class="shelf-location">
                    <div>
                        <label for="book-row">New Shelf Row (Hàng):</label>
                        <input type="number" id="book-row" name="book-row" min="1" placeholder="Enter new row (or leave blank)">
                    </div>
                    <div>
                        <label for="book-col">New Shelf Column (Cột):</label>
                        <input type="number" id="book-col" name="book-col" min="1" placeholder="Enter new column (or leave blank)">
                    </div>
                </div>
                
                <button type="submit">Update Book/Location</button>
            </form>
            <p style="margin-top: 15px; color: #d9534f; font-weight: bold;">*WARNING: Setting Copies to 0 will remove the book category permanently from the system.</p>
        </div>

        <div id="seeker-section" class="section">
            <h2>Book Seeker: Find & Borrow Book</h2>
            <form id="seeker-form">
                <label for="seeker-book-select">Book Category to Borrow:</label>
                <select id="seeker-book-select" required>
                    <option value="" disabled selected>-- Select a book category --</option>
                    </select>

                <label for="borrow-count">Number of Copies to Borrow:</label>
                <input type="number" id="borrow-count" name="borrow-count" min="1" required>

                <button type="submit">Check & Borrow</button>
            </form>
            <p id="seeker-status" style="margin-top: 15px; font-weight: bold; color: #0275d8;"></p>
        </div>

    </div>
    
    <div id="location-modal" class="modal">
        <div class="modal-content">
            <h3>Confirm Book Location</h3>
            <p id="modal-location-display">Row: ... ; Column: ...</p>
            <div class="modal-actions">
                <button id="confirm-borrow">Confirm Borrow</button> 
                <button id="cancel-borrow">Cancel</button>
            </div>
        </div>
    </div>
    
    <div id="manager-password-modal" class="modal">
        <div class="modal-content">
            <h3>Manager Login</h3>
            <form id="password-form">
                <label for="manager-password-input">Enter Manager Password:</label>
                <input type="password" id="manager-password-input" required>
                <button type="submit" id="login-btn">Login</button>
            </form>
        </div>
    </div>

    <div id="generic-alert-modal" class="modal">
        <div class="modal-content">
            <h3 id="alert-title">Notification</h3>
            <p id="alert-message">This is a generic message.</p>
            <button id="alert-ok-btn">OK</button>
        </div>
    </div>


    <script>
        // --- START: THAY ĐỔI LỚN ---
        // Sẽ được điền dữ liệu từ ESP khi tải trang, không còn là object rỗng
        let bookStock = {}; 
        
        // Mật khẩu và các endpoint
        const MANAGER_PASSWORD = "admin123";
        const ESP_ENDPOINT = "http://192.168.4.1/data_sync"; 
        const ESP_GET_BOOKS_ENDPOINT = "http://192.168.4.1/get_books";

        // Biến lưu trữ thông tin mượn tạm thời cho Modal (không đổi)
        let tempBorrow = {
            category: null,
            count: 0,
            location: null 
        };

        // --- Hàm tiện ích: Định dạng số ít/số nhiều cho "copy/copies" ---
        function formatCopies(count) {
            const num = parseInt(count);
            if (isNaN(num) || num < 0) return "copies"; 
            return num === 1 ? "copy" : "copies";
        }
        
        // --- HÀM GỬI DỮ LIỆU ĐẾN ESP01 (HTTP POST) ---
        function sendDataToESP(extraData = null, action = "Update") {
            const dataToSend = {
                action: action,
                book_stock: bookStock, // Luôn gửi toàn bộ kho sách lên để đồng bộ
            };

            if (extraData) {
                Object.assign(dataToSend, extraData);
            }

            const jsonString = JSON.stringify(dataToSend);

            console.log(`[ESP Sync] Sending Data (Action: ${action}):\n${jsonString}`);
            
            fetch(ESP_ENDPOINT, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json', 
                },
                body: jsonString 
            })
            .then(response => {
                if (!response.ok) {
                    console.error(`[ESP Sync] HTTP error! status: ${response.status}`);
                    return response.text().then(text => { throw new Error(text) });
                }
                console.log("[ESP Sync] Data sent successfully to ESP.");
            })
            .catch(error => {
                console.error("[ESP Sync] Network/Server Error. Ensure ESP is running at 192.168.4.1:", error);
            });
        }
        
        // --- Hàm thay thế cho window.alert() ---
        // function customAlert(title, message, type = 'info') {
        //     const modal = document.getElementById('generic-alert-modal');
        //     const titleEl = document.getElementById('alert-title');
        //     const messageEl = document.getElementById('alert-message');
            
        //     titleEl.textContent = title;
        //     messageEl.textContent = message;

        //     titleEl.className = '';
        //     if (type === 'success') {
        //         titleEl.classList.add('success-color');
        //     } else if (type === 'error') {
        //         titleEl.classList.add('error-color');
        //     } else {
        //         titleEl.classList.add('info-color');
        //     }
            
        //     modal.style.display = 'block';

        //     document.getElementById('alert-ok-btn').onclick = function() {
        //         modal.style.display = 'none';
        //     };
        // }

        function customAlert(title, message, type = 'info', onOkCallback = null) {
    const modal = document.getElementById('generic-alert-modal');
    const titleEl = document.getElementById('alert-title');
    const messageEl = document.getElementById('alert-message');
    
    titleEl.textContent = title;
    messageEl.textContent = message;

    titleEl.className = '';
    if (type === 'success') {
        titleEl.classList.add('success-color');
    } else if (type === 'error') {
        titleEl.classList.add('error-color');
    } else {
        titleEl.classList.add('info-color');
    }
    
    modal.style.display = 'block';

    document.getElementById('alert-ok-btn').onclick = function() {
        modal.style.display = 'none';
        // Nếu có hàm callback được truyền vào, thực thi nó
        if (typeof onOkCallback === 'function') {
            onOkCallback();
        }
    };
}
        
        // --- Core Functions ---

        function openPasswordModal() {
            const isManagerActive = document.getElementById('manager-section').classList.contains('active');
            if (isManagerActive) return;
            
            document.getElementById('manager-password-modal').style.display = 'block';
            document.getElementById('manager-password-input').value = ''; 
            document.getElementById('manager-password-input').focus();
        }

        document.getElementById('password-form').addEventListener('submit', function(event) {
            event.preventDefault();
            const inputPassword = document.getElementById('manager-password-input').value;
            
            if (inputPassword === MANAGER_PASSWORD) {
                document.getElementById('manager-password-modal').style.display = 'none'; 
                showSection('manager'); 
            } else {
                document.getElementById('manager-password-modal').style.display = 'none'; 
                customAlert("Access Denied", "Incorrect Password. Please try again.", 'error');
                document.getElementById('manager-password-input').value = ''; 
            }
        });

        function showSection(role) {
            document.getElementById('manager-section').classList.remove('active');
            document.getElementById('seeker-section').classList.remove('active');

            if (role === 'manager') {
                document.getElementById('manager-section').classList.add('active');
                populateBookSelect();
            } else if (role === 'seeker') {
                document.getElementById('seeker-section').classList.add('active');
                populateSeekerSelect();
            }
            updateStockDisplay();
        }

        function updateStockDisplay() {
            const stockDisplay = document.getElementById('stock-display');
            stockDisplay.innerHTML = ''; 

            const stockKeys = Object.keys(bookStock).sort();
            let hasBooks = false;

            stockKeys.forEach(category => {
                const data = bookStock[category];
                if (data.count > 0) { 
                    hasBooks = true;
                    const item = document.createElement('div');
                    item.className = 'book-item';
                    item.innerHTML = `
                        <span class="book-name">${category}</span>
                        <span class="book-count">${data.count} ${formatCopies(data.count)}</span>
                    `;
                    stockDisplay.appendChild(item);
                }
            });

            if (!hasBooks) {
                stockDisplay.innerHTML = '<p style="text-align: center; color: #888;">No books currently in stock. Manager needs to set up.</p>';
            }
        }
        
        function populateBookSelect() {
            const select = document.getElementById('book-select');
            
            while (select.options.length > 2) {
                select.remove(2);
            }
            
            const stockKeys = Object.keys(bookStock).sort();

            stockKeys.forEach(category => {
                const data = bookStock[category];
                const countDisplay = data.count > 0 ? `${data.count} copies` : `0 copies (Inactive)`;
                const option = document.createElement('option');
                option.value = category;
                option.textContent = `${category} (${countDisplay}, R${data.row}, C${data.column})`;
                select.appendChild(option);
            });
            
            select.value = ''; 
            updateManagerForm(); 
        }

        function populateSeekerSelect() {
            const select = document.getElementById('seeker-book-select');
            
            while (select.options.length > 1) {
                select.remove(1);
            }
            
            const stockKeys = Object.keys(bookStock).sort();

            stockKeys.forEach(category => {
                const data = bookStock[category];
                
                if (data.count > 0) {
                    const option = document.createElement('option');
                    option.value = category;
                    option.textContent = `${category} (${data.count} ${formatCopies(data.count)} available)`;
                    select.appendChild(option);
                }
            });
            
            select.value = '';
        }

        function updateManagerForm() {
            const selectElement = document.getElementById('book-select');
            const selectedCategory = selectElement.value;
            const infoDisplay = document.getElementById('manager-book-info');
            const newBookGroup = document.getElementById('new-book-name-group');

            const oldSelectedValue = selectedCategory;

            document.getElementById('manager-form').reset();
            selectElement.value = oldSelectedValue;

            if (oldSelectedValue === 'NEW_BOOK') { 
                newBookGroup.style.display = 'block';
                infoDisplay.style.display = 'none';
                
                document.getElementById('new-book-name').required = true;
                document.getElementById('book-count').required = true;
                document.getElementById('book-row').required = true;
                document.getElementById('book-col').required = true;
            } else if (oldSelectedValue && oldSelectedValue !== 'NEW_BOOK') {
                newBookGroup.style.display = 'none';
                infoDisplay.style.display = 'block';
                
                const data = bookStock[oldSelectedValue];
                document.getElementById('current-count').textContent = data.count;
                document.getElementById('current-row').textContent = data.row;
                document.getElementById('current-col').textContent = data.column;
                
                document.getElementById('new-book-name').required = false;
                document.getElementById('book-count').required = false;
                document.getElementById('book-row').required = false;
                document.getElementById('book-col').required = false;

            } else {
                newBookGroup.style.display = 'none';
                infoDisplay.style.display = 'none';
                document.getElementById('new-book-name').required = false;
                document.getElementById('book-count').required = false;
                document.getElementById('book-row').required = false;
                document.getElementById('book-col').required = false;
            }
        }

        // --- Manager Form Submission ---
        document.getElementById('manager-form').addEventListener('submit', function(event) {
            event.preventDefault();

            const selectElement = document.getElementById('book-select');
            const selectedCategory = selectElement.value;
            
            const newCountInput = document.getElementById('book-count');
            const newRowInput = document.getElementById('book-row');
            const newColInput = document.getElementById('book-col');

            let success = false;
            let alertMsg = '';
            let alertType = 'info';

            if (selectedCategory === 'NEW_BOOK') {
                const finalCategory = document.getElementById('new-book-name').value.trim();
                const newCount = parseInt(newCountInput.value);
                const newRow = parseInt(newRowInput.value);
                const newCol = parseInt(newColInput.value);
                
                if (!finalCategory || isNaN(newCount) || newCount < 0 || isNaN(newRow) || newRow < 1 || isNaN(newCol) || newCol < 1) {
                    alertMsg = 'For a NEW BOOK, please fill in ALL fields with valid data (Count ≥ 0, Row/Col ≥ 1).';
                    alertType = 'error';
                    customAlert("Input Error", alertMsg, alertType);
                    return;
                }
                if (bookStock.hasOwnProperty(finalCategory)) {
                    alertMsg = `Category '${finalCategory}' already exists. Please select it from the list to update.`;
                    alertType = 'error';
                    customAlert("Creation Failed", alertMsg, alertType);
                    return;
                }
                
                bookStock[finalCategory] = { count: newCount, row: newRow, column: newCol };
                alertMsg = `New category '${finalCategory}' added with ${newCount} ${formatCopies(newCount)} at R${newRow}, C${newCol}.`;
                alertType = 'success';
                success = true;

            } else if (selectedCategory && selectedCategory !== 'NEW_BOOK') {
                const currentData = bookStock[selectedCategory];
                let updated = false;
                let isDeleted = false; 

                if (newCountInput.value.trim() !== '') {
                    const newCount = parseInt(newCountInput.value);
                    if (!isNaN(newCount) && newCount >= 0) {
                        if (newCount === 0) {
                            delete bookStock[selectedCategory];
                            isDeleted = true;
                        } else {
                            currentData.count = newCount;
                        }
                        updated = true;
                    } else {
                        alertMsg = 'Invalid value for New Total Number of Copies. Please enter a non-negative number.';
                        alertType = 'error';
                        customAlert("Update Failed", alertMsg, alertType);
                        return;
                    }
                }
                
                if (!isDeleted) {
                    if (newRowInput.value.trim() !== '') {
                        const newRow = parseInt(newRowInput.value);
                        if (!isNaN(newRow) && newRow >= 1) {
                            currentData.row = newRow;
                            updated = true;
                        } else {
                            alertMsg = 'Invalid value for New Shelf Row. Please enter a number ≥ 1.';
                            alertType = 'error';
                            customAlert("Update Failed", alertMsg, alertType);
                            return;
                        }
                    }

                    if (newColInput.value.trim() !== '') {
                        const newCol = parseInt(newColInput.value);
                        if (!isNaN(newCol) && newCol >= 1) {
                            currentData.column = newCol;
                            updated = true;
                        } else {
                            alertMsg = 'Invalid value for New Shelf Column. Please enter a number ≥ 1.';
                            alertType = 'error';
                            customAlert("Update Failed", alertMsg, alertType);
                            return;
                        }
                    }
                }

                if (isDeleted) {
                    alertMsg = `Category '${selectedCategory}' has been PERMANENTLY REMOVED (Copies set to 0).`;
                    alertType = 'success';
                    success = true;
                } else if (updated) {
                    alertMsg = `Category '${selectedCategory}' updated.\nNew Data: ${currentData.count} ${formatCopies(currentData.count)} at R${currentData.row}, C${currentData.column}.`;
                    alertType = 'success';
                    success = true;
                } else {
                    alertMsg = 'No changes were made. All update fields were left blank or invalid.';
                    alertType = 'info';
                }
            } else {
                alertMsg = 'Please select a book category or "Add new book" first.';
                alertType = 'error';
                customAlert("Action Required", alertMsg, alertType);
                return;
            }

            if (success) {
                customAlert(alertType === 'success' ? "Update Successful" : "Information", alertMsg, alertType);
                
                document.getElementById('manager-form').reset();
                selectElement.value = ''; 
                
                refreshAllUI();
                
                sendDataToESP(null, "Manager Update"); 
            }
        });


        // --- Seeker Form Submission ---
        document.getElementById('seeker-form').addEventListener('submit', function(event) {
            event.preventDefault();

            const searchBook = document.getElementById('seeker-book-select').value.trim();
            const borrowCount = parseInt(document.getElementById('borrow-count').value);
            const statusMessage = document.getElementById('seeker-status');
            
            statusMessage.textContent = ''; 
            statusMessage.style.color = '#0275d8'; 

            if (!searchBook || isNaN(borrowCount) || borrowCount <= 0) {
                customAlert("Input Error", 'Please select a book category and enter a valid number of copies to borrow (at least 1).', 'error');
                return;
            }

            const bookData = bookStock[searchBook];
            const currentStock = bookData ? bookData.count : 0;

            if (currentStock >= borrowCount) {
                tempBorrow.category = searchBook;
                tempBorrow.count = borrowCount;
                tempBorrow.location = `R${bookData.row}C${bookData.column}`; 

                document.getElementById('modal-location-display').innerHTML = 
                    `Row: ${bookData.row} ; Column: ${bookData.column}`;

                document.getElementById('location-modal').style.display = 'block';

            } else {
                const errorMsg = `Sorry, only ${currentStock} ${formatCopies(currentStock)} of '${searchBook}' are available. Cannot borrow ${borrowCount}.`;
                customAlert("Borrowing Failed", errorMsg, 'error');
                statusMessage.textContent = ''; 
            }

            document.getElementById('seeker-form').reset();
            document.getElementById('seeker-book-select').value = '';
        });

        // --- Logic xử lý Modal ---

        // Nút Confirm Borrow
        // document.getElementById('confirm-borrow').addEventListener('click', function() {
        //     const category = tempBorrow.category;
        //     const count = tempBorrow.count;
        //     const location = tempBorrow.location;
        //     const bookData = bookStock[category];
        //     const statusMessage = document.getElementById('seeker-status');

        //     bookData.count -= count;
            
        //     document.getElementById('location-modal').style.display = 'none';
            
        //     const extraData = {
        //         borrow_location: location,
        //         borrowed_category: category,
        //         borrowed_count: count
        //     };
        //     sendDataToESP(extraData, "Confirmed Borrow"); 

        //     const successMsg = `You have successfully borrowed ${count} ${formatCopies(count)} of '${category}'.\n${bookData.count} ${formatCopies(bookData.count)} remaining.`;
        //     customAlert("Borrowing Successful!", successMsg, 'success');
            
        //     statusMessage.textContent = ''; 

        //     refreshAllUI();
        // });
        // --- BƯỚC 2: Sửa đổi hàm xử lý sự kiện 'confirm-borrow' ---
document.getElementById('confirm-borrow').addEventListener('click', function() {
    const category = tempBorrow.category;
    const count = tempBorrow.count;
    const location = tempBorrow.location;
    const bookData = bookStock[category];
    const statusMessage = document.getElementById('seeker-status');

    // Perform transaction (subtract books)
    bookData.count -= count;
    
    document.getElementById('location-modal').style.display = 'none';
    
    const extraData = {
        borrow_location: location,
        borrowed_category: category,
        borrowed_count: count
    };
    // Gửi tín hiệu báo mượn sách thành công và vị trí (không đổi)
    sendDataToESP(extraData, "Confirmed Borrow"); 

    const successMsg = `You have successfully borrowed ${count} ${formatCopies(count)} of '${category}'.\n${bookData.count} ${formatCopies(bookData.count)} remaining.`;
    
    // THAY ĐỔI Ở ĐÂY:
    // Gọi customAlert và truyền vào một hàm callback
    // Hàm này sẽ được thực thi khi người dùng nhấn "OK"
    customAlert("Borrowing Successful!", successMsg, 'success', function() {
        console.log("User confirmed success. Sending 'off' signal trigger.");
        // Gửi một hành động mới để báo cho ESP biết là người dùng đã xong
        sendDataToESP(null, "Borrowing Done"); 
    });
    
    statusMessage.textContent = ''; 

    populateSeekerSelect();
    updateStockDisplay();
});

        // Nút Cancel
        document.getElementById('cancel-borrow').addEventListener('click', function() {
            document.getElementById('location-modal').style.display = 'none';
            
            sendDataToESP(null, "Borrow Cancelled"); 

            document.getElementById('seeker-status').textContent = 'Borrowing cancelled. Please select a book again.';
            document.getElementById('seeker-status').style.color = '#0275d8';
            tempBorrow = { category: null, count: 0, location: null };
        });

        // --- BỔ SUNG: HÀM CẬP NHẬT GIAO DIỆN TOÀN DIỆN ---
        function refreshAllUI() {
            updateStockDisplay();
            populateBookSelect();
            populateSeekerSelect();
            // Không cần gọi updateManagerForm() ở đây vì populateBookSelect đã gọi nó rồi
        }

        // --- THAY ĐỔI: LOGIC KHỞI TẠO DỮ LIỆU KHI TẢI TRANG ---
        function initializeData() {
            console.log("Fetching initial data from ESP...");
            fetch(ESP_GET_BOOKS_ENDPOINT)
                .then(response => {
                    if (!response.ok) {
                        throw new Error(`HTTP error! status: ${response.status}`);
                    }
                    return response.json();
                })
                .then(data => {
                    console.log("Successfully fetched data from ESP:", data);
                    // Gán dữ liệu từ ESP vào biến bookStock
                    bookStock = data; 
                    // Sau khi có dữ liệu, cập nhật toàn bộ giao diện
                    refreshAllUI();
                })
                .catch(error => {
                    console.error("Could not fetch data from ESP. Using empty stock. Error:", error);
                    // Nếu lỗi (ví dụ ESP chưa sẵn sàng), vẫn cập nhật UI với dữ liệu rỗng
                    bookStock = {};
                    refreshAllUI();
                    customAlert("Connection Error", "Could not connect to the Smart Library device. Please check your connection and reload.", "error");
                });
        }
    
        // Initialize stock display and select on load
        window.onload = function() {
            // Chỉ gọi hàm khởi tạo mới để lấy dữ liệu từ ESP
            initializeData(); 
        };
    </script>
</body>
</html>
)rawliteral";

#endif