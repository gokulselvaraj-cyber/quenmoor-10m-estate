# Broker Incident

Finance reconciles the broker incident totals against the ledger at the end of each period.
The broker incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Operations team.
