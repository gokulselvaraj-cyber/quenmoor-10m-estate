# Emea2Inland Ledger

Every change to a emea2inland ledger is written to the audit table with the user id and a timestamp.
The emea2inland ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Claims team.
