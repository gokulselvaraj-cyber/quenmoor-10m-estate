# Baltic1Offshore Allocation

Every change to a baltic1offshore allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1offshore allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Claims team.
