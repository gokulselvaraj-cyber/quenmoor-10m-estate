# Baltic1Liability Recovery

The nightly batch picks up open baltic1liability recovery records and carries them into the bordereau extract.
The baltic1liability recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| created by | str | 12 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Operations team.
