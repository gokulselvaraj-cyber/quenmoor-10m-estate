# Iberia Transit Audit

Every change to a iberia transit audit is written to the audit table with the user id and a timestamp.
The iberia transit audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| priority | int | 3 |
| effective date | date | 8 |
| currency code | code | 3 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Finance team.
