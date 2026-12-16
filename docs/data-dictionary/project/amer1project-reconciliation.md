# Amer1Project Reconciliation

The amer1project reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1project reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Finance team.
