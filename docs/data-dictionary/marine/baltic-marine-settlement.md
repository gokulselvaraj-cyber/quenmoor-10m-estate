# Baltic Marine Settlement

The nightly batch picks up open baltic marine settlement records and carries them into the bordereau extract.
The baltic marine settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| status code | code | 3 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
