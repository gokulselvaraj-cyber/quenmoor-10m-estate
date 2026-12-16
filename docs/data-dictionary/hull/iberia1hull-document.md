# Iberia1Hull Document

The iberia1hull document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1hull document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Finance team.
