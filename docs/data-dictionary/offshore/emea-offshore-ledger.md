# Emea Offshore Ledger

Finance reconciles the emea offshore ledger totals against the ledger at the end of each period.
Every change to a emea offshore ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| line count | int | 5 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Finance team.
