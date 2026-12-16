# Baltic1Fleet Document

The baltic1fleet document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1fleet document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Reinsurance team.
