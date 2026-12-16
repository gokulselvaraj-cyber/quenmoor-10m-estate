# Iberia Hull Journal

The iberia hull journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Finance team.
