# Iberia1Transit Container

Finance reconciles the iberia1transit container totals against the ledger at the end of each period.
The iberia1transit container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Reinsurance team.
