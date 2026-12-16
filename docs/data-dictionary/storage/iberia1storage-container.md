# Iberia1Storage Container

The iberia1storage container is created when the broker binds cover and is closed once the final settlement is posted.
The iberia1storage container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.
