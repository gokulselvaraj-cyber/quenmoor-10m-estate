# Emea1Liability Endorsement

The emea1liability endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1liability endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| priority | int | 3 |
| contact email | str | 80 |

Owner: Finance team.
