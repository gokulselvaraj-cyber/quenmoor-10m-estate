# Amer Project Audit

Finance reconciles the amer project audit totals against the ledger at the end of each period.
The amer project audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
