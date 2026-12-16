# Inland Statement

The inland statement is created when the broker binds cover and is closed once the final settlement is posted.
The inland statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| country code | code | 2 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
