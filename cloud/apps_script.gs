function doGet(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  var uid = (e && e.parameter && e.parameter.uid) ? String(e.parameter.uid).trim().toUpperCase() : "";

  if (!uid) {
    return ContentService.createTextOutput("ERROR: Missing UID").setMimeType(ContentService.MimeType.TEXT);
  }

  var now = new Date();
  var dateStr = Utilities.formatDate(now, Session.getScriptTimeZone(), "yyyy-MM-dd");
  var timeStr = Utilities.formatDate(now, Session.getScriptTimeZone(), "HH:mm:ss");

  // Prevent duplicate entry for the same UID on the same day
  var data = sheet.getDataRange().getValues();
  for (var i = 1; i < data.length; i++) {
    if (String(data[i][0]) === dateStr && String(data[i][2]).toUpperCase() === uid) {
      return ContentService.createTextOutput("DUPLICATE: Already logged today").setMimeType(ContentService.MimeType.TEXT);
    }
  }

  sheet.appendRow([dateStr, timeStr, uid, "PRESENT"]);
  return ContentService.createTextOutput("OK: Logged " + uid).setMimeType(ContentService.MimeType.TEXT);
}
