# Nordic1Inland Surveyor

Every change to a nordic1inland surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1inland surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| created ts | ts | 26 |
| effective date | date | 8 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Finance team.
