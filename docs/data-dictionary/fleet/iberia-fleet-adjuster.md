# Iberia Fleet Adjuster

The iberia fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia fleet adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| quantity | int | 9 |
| net amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
