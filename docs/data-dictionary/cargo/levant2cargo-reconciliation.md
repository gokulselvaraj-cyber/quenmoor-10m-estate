# Levant2Cargo Reconciliation

The levant2cargo reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2cargo reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| created by | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
