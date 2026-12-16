# Baltic1Marine Premium

The baltic1marine premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
