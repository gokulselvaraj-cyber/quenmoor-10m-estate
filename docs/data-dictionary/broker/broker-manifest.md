# Broker Manifest

The broker manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open broker manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| container count | int | 5 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Underwriting team.
