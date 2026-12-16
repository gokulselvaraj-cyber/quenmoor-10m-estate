# Iberia1Reinsurance Lineslip

The iberia1reinsurance lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1reinsurance lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Operations team.
