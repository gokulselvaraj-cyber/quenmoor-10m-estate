# Iberia Inland Instalment

The nightly batch picks up open iberia inland instalment records and carries them into the bordereau extract.
The iberia inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Reinsurance team.
