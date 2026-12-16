# Emea1Inland Condition

The emea1inland condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1inland condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| container count | int | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Operations team.
