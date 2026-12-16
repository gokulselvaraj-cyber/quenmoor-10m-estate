# Emea1Transit Invoice

The emea1transit invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1transit invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Underwriting team.
