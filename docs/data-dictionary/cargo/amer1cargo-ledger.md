# Amer1Cargo Ledger

Finance reconciles the amer1cargo ledger totals against the ledger at the end of each period.
The amer1cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| line count | int | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Underwriting team.
