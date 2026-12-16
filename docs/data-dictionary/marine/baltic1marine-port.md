# Baltic1Marine Port

The baltic1marine port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1marine port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| country code | code | 2 |
| updated ts | ts | 26 |
| container count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Finance team.
