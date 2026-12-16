# Baltic Cargo Certificate

Every change to a baltic cargo certificate is written to the audit table with the user id and a timestamp.
The baltic cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| status code | code | 3 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Finance team.
