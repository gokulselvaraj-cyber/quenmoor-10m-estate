# Iberia Project Peril

The iberia project peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia project peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| country code | code | 2 |
| contact email | str | 80 |
| peril code | code | 4 |
| line count | int | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| lien flag | bool | 1 |

Owner: Operations team.
