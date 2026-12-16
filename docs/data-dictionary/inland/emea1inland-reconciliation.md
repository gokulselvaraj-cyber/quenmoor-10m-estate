# Emea1Inland Reconciliation

Every change to a emea1inland reconciliation is written to the audit table with the user id and a timestamp.
The emea1inland reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Operations team.
