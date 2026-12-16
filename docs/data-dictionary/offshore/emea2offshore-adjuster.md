# Emea2Offshore Adjuster

Every change to a emea2offshore adjuster is written to the audit table with the user id and a timestamp.
The emea2offshore adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 16 |
| settlement date | date | 8 |
| country code | code | 2 |
| quantity | int | 9 |
| peril code | code | 4 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Finance team.
