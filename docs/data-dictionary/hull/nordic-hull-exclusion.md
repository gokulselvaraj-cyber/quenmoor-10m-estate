# Nordic Hull Exclusion

The nordic hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic hull exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Operations team.
