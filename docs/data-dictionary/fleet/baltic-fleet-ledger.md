# Baltic Fleet Ledger

Every change to a baltic fleet ledger is written to the audit table with the user id and a timestamp.
The baltic fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Finance team.
