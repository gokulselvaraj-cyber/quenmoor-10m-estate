# Emea1Liability Excess

Finance reconciles the emea1liability excess totals against the ledger at the end of each period.
Every change to a emea1liability excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
