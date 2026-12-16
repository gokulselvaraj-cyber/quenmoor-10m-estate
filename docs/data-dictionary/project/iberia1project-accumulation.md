# Iberia1Project Accumulation

The iberia1project accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1project accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| status code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
