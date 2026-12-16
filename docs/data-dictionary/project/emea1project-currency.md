# Emea1Project Currency

Finance reconciles the emea1project currency totals against the ledger at the end of each period.
The emea1project currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| port of loading | str | 5 |
| peril code | code | 4 |
| container count | int | 5 |
| quantity | int | 9 |
| settlement date | date | 8 |
| contact email | str | 80 |

Owner: Claims team.
