# Apac1Offshore Condition

The apac1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1offshore condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Underwriting team.
