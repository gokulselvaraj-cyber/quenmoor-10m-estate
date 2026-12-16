# Nordic Project Endorsement

The nordic project endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic project endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
