# Gulf1Hull Excess

Every change to a gulf1hull excess is written to the audit table with the user id and a timestamp.
The gulf1hull excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| status code | code | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
