# Iberia Reinsurance Statement

Finance reconciles the iberia reinsurance statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia reinsurance statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Finance team.
