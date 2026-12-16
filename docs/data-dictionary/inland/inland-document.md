# Inland Document

The nightly batch picks up open inland document records and carries them into the bordereau extract.
The inland document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
