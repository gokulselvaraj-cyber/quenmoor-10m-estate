# Amer1Inland Route

Every change to a amer1inland route is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1inland route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Finance team.
