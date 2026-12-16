# Iberia Offshore Rate

Finance reconciles the iberia offshore rate totals against the ledger at the end of each period.
The iberia offshore rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Operations team.
