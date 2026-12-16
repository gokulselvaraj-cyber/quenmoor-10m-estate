# Baltic1Fleet Settlement

The baltic1fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1fleet settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
