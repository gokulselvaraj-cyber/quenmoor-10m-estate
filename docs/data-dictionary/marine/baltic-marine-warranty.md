# Baltic Marine Warranty

The nightly batch picks up open baltic marine warranty records and carries them into the bordereau extract.
The baltic marine warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Underwriting team.
