# Amer1Transit Reconciliation

Finance reconciles the amer1transit reconciliation totals against the ledger at the end of each period.
The amer1transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Operations team.
