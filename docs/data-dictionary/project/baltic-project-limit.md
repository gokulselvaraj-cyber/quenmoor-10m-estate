# Baltic Project Limit

Finance reconciles the baltic project limit totals against the ledger at the end of each period.
The baltic project limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| status code | code | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
