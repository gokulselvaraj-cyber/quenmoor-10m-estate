# Iberia1Offshore Condition

Every change to a iberia1offshore condition is written to the audit table with the user id and a timestamp.
The iberia1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
