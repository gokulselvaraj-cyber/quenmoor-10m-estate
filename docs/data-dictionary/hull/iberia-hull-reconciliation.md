# Iberia Hull Reconciliation

The iberia hull reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.
