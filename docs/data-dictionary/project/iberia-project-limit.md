# Iberia Project Limit

The iberia project limit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia project limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Operations team.
