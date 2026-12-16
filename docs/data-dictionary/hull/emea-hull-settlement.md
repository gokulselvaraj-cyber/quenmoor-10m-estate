# Emea Hull Settlement

The emea hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea hull settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Operations team.
