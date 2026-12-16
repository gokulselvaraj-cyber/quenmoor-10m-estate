# Levant Hull Slip

The levant hull slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant hull slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 16 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |

Owner: Operations team.
