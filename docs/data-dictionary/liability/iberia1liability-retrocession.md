# Iberia1Liability Retrocession

The iberia1liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1liability retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Operations team.
