# Iberia Project Adjuster

Every change to a iberia project adjuster is written to the audit table with the user id and a timestamp.
The iberia project adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| country code | code | 2 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
