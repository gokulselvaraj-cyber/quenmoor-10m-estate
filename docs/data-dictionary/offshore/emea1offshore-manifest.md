# Emea1Offshore Manifest

The nightly batch picks up open emea1offshore manifest records and carries them into the bordereau extract.
The emea1offshore manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| remarks | str | 120 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |

Owner: Underwriting team.
