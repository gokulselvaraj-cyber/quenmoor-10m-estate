# Apac Offshore Cession

Every change to a apac offshore cession is written to the audit table with the user id and a timestamp.
The apac offshore cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Operations team.
