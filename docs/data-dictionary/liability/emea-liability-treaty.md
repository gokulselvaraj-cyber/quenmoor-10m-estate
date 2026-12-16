# Emea Liability Treaty

The nightly batch picks up open emea liability treaty records and carries them into the bordereau extract.
The emea liability treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 16 |
| approved flag | bool | 1 |
| created by | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Underwriting team.
