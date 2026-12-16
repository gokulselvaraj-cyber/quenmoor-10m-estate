# Baltic Fleet Accumulation

The baltic fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic fleet accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Operations team.
