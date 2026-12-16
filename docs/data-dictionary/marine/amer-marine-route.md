# Amer Marine Route

Finance reconciles the amer marine route totals against the ledger at the end of each period.
The amer marine route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
