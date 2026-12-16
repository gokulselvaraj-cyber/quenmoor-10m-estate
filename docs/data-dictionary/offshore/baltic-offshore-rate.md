# Baltic Offshore Rate

Every change to a baltic offshore rate is written to the audit table with the user id and a timestamp.
The baltic offshore rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
