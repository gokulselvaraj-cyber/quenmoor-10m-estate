# Baltic Hull Lineslip

The nightly batch picks up open baltic hull lineslip records and carries them into the bordereau extract.
The baltic hull lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| effective date | date | 8 |
| expiry date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
