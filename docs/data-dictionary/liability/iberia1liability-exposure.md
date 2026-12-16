# Iberia1Liability Exposure

The iberia1liability exposure is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1liability exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| priority | int | 3 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Operations team.
