# Emea Marine Reconciliation

Finance reconciles the emea marine reconciliation totals against the ledger at the end of each period.
The emea marine reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| container count | int | 5 |

Owner: Reinsurance team.
