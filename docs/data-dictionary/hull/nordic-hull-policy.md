# Nordic Hull Policy

The nordic hull policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Operations team.
