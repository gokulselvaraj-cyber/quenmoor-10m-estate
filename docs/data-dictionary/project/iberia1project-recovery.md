# Iberia1Project Recovery

The iberia1project recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1project recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Operations team.
