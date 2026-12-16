# Iberia1Broker Incident

The iberia1broker incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1broker incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Operations team.
