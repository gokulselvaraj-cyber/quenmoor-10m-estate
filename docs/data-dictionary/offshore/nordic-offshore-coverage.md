# Nordic Offshore Coverage

The nordic offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| status code | code | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Finance team.
