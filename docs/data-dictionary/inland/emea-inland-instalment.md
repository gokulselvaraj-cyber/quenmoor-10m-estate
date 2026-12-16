# Emea Inland Instalment

Finance reconciles the emea inland instalment totals against the ledger at the end of each period.
The emea inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| peril code | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
