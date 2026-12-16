# Iberia1Reinsurance Cession

Finance reconciles the iberia1reinsurance cession totals against the ledger at the end of each period.
The iberia1reinsurance cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Claims team.
