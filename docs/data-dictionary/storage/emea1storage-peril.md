# Emea1Storage Peril

The emea1storage peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Underwriting team.
