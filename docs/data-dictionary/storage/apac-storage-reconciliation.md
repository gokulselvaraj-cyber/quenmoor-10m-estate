# Apac Storage Reconciliation

Finance reconciles the apac storage reconciliation totals against the ledger at the end of each period.
Finance reconciles the apac storage reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
