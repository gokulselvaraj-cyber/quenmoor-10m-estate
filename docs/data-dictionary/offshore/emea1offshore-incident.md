# Emea1Offshore Incident

Finance reconciles the emea1offshore incident totals against the ledger at the end of each period.
Every change to a emea1offshore incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Operations team.
