# Apac1Hull Cession

Finance reconciles the apac1hull cession totals against the ledger at the end of each period.
The apac1hull cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |

Owner: Finance team.
