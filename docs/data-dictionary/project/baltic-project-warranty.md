# Baltic Project Warranty

Finance reconciles the baltic project warranty totals against the ledger at the end of each period.
The baltic project warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Underwriting team.
