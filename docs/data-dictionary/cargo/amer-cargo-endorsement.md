# Amer Cargo Endorsement

The amer cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer cargo endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
