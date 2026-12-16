# Apac1Hull Journal

Finance reconciles the apac1hull journal totals against the ledger at the end of each period.
The apac1hull journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| priority | int | 3 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Finance team.
