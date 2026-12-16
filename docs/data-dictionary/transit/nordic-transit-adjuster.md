# Nordic Transit Adjuster

The nightly batch picks up open nordic transit adjuster records and carries them into the bordereau extract.
The nordic transit adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Operations team.
