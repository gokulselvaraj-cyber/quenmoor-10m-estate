# Baltic1Cargo Reconciliation

Every change to a baltic1cargo reconciliation is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1cargo reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
