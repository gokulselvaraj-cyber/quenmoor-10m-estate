# Nordic1Cargo Reconciliation

The nordic1cargo reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1cargo reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Reinsurance team.
