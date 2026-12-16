# Levant Marine Coverage

The levant marine coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
