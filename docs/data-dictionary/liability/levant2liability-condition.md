# Levant2Liability Condition

Underwriting authority limits apply to the levant2liability condition; amounts above the limit go to a referral queue.
Finance reconciles the levant2liability condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| line count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
