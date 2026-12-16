# Levant2Storage Reconciliation

Finance reconciles the levant2storage reconciliation totals against the ledger at the end of each period.
The levant2storage reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |

Owner: Operations team.
