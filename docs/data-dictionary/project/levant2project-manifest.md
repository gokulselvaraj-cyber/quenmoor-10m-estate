# Levant2Project Manifest

Finance reconciles the levant2project manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2project manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Finance team.
