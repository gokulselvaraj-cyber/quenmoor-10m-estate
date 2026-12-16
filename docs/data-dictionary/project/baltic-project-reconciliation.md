# Baltic Project Reconciliation

The baltic project reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic project reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Operations team.
