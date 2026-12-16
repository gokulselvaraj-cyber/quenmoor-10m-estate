# Iberia Broker Salvage

The nightly batch picks up open iberia broker salvage records and carries them into the bordereau extract.
The iberia broker salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Claims team.
