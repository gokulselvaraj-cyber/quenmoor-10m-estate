# Apac1Transit Commission

Every change to a apac1transit commission is written to the audit table with the user id and a timestamp.
The apac1transit commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 12 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Finance team.
