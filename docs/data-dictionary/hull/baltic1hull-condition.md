# Baltic1Hull Condition

The nightly batch picks up open baltic1hull condition records and carries them into the bordereau extract.
The baltic1hull condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Finance team.
