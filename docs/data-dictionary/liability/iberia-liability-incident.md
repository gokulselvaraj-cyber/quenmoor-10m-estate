# Iberia Liability Incident

The iberia liability incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia liability incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| currency code | code | 3 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
