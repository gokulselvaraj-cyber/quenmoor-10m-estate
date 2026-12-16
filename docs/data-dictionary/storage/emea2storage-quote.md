# Emea2Storage Quote

The nightly batch picks up open emea2storage quote records and carries them into the bordereau extract.
The emea2storage quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Operations team.
