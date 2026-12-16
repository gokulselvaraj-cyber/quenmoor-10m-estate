# Baltic1Hull Claim

Finance reconciles the baltic1hull claim totals against the ledger at the end of each period.
The baltic1hull claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Operations team.
