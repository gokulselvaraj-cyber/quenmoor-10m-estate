# Nordic Transit Manifest

The nordic transit manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic transit manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Operations team.
