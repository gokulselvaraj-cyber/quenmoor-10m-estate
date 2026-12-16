# Baltic Liability Tariff

Finance reconciles the baltic liability tariff totals against the ledger at the end of each period.
The baltic liability tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Operations team.
