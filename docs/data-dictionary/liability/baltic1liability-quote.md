# Baltic1Liability Quote

Finance reconciles the baltic1liability quote totals against the ledger at the end of each period.
The baltic1liability quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
