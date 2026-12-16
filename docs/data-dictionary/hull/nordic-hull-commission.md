# Nordic Hull Commission

The nordic hull commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic hull commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| country code | code | 2 |
| line count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Operations team.
