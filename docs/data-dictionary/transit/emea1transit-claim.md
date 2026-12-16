# Emea1Transit Claim

The nightly batch picks up open emea1transit claim records and carries them into the bordereau extract.
The emea1transit claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| priority | int | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
