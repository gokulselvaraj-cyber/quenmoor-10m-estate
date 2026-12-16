# Iberia Hull Container

Finance reconciles the iberia hull container totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia hull container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| line count | int | 5 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Finance team.
