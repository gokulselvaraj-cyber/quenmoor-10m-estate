# Emea1Inland Ledger

Every change to a emea1inland ledger is written to the audit table with the user id and a timestamp.
The emea1inland ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Finance team.
