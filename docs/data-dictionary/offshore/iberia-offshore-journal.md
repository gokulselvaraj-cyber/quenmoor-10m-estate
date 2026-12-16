# Iberia Offshore Journal

The nightly batch picks up open iberia offshore journal records and carries them into the bordereau extract.
The iberia offshore journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| country code | code | 2 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |

Owner: Underwriting team.
