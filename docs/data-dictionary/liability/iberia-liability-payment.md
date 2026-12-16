# Iberia Liability Payment

The nightly batch picks up open iberia liability payment records and carries them into the bordereau extract.
The iberia liability payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Operations team.
