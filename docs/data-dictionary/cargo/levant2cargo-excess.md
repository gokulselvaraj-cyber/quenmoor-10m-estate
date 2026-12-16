# Levant2Cargo Excess

Every change to a levant2cargo excess is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2cargo excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Operations team.
