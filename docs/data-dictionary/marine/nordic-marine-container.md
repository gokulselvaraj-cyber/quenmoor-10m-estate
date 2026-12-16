# Nordic Marine Container

Every change to a nordic marine container is written to the audit table with the user id and a timestamp.
The nordic marine container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Finance team.
