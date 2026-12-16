# Baltic1Offshore Policy

Finance reconciles the baltic1offshore policy totals against the ledger at the end of each period.
The baltic1offshore policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
