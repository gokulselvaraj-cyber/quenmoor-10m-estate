# Levant2Project Reconciliation

Finance reconciles the levant2project reconciliation totals against the ledger at the end of each period.
Every change to a levant2project reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| remarks | str | 120 |
| line count | int | 5 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.
