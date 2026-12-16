# Apac Fleet Rate

Every change to a apac fleet rate is written to the audit table with the user id and a timestamp.
The apac fleet rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Operations team.
