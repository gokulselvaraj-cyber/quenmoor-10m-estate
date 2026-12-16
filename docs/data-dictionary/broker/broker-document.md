# Broker Document

The broker document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the broker document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |
| priority | int | 3 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
