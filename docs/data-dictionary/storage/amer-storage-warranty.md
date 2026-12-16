# Amer Storage Warranty

The nightly batch picks up open amer storage warranty records and carries them into the bordereau extract.
The amer storage warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Claims team.
