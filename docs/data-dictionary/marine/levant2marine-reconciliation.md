# Levant2Marine Reconciliation

The levant2marine reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2marine reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Reinsurance team.
