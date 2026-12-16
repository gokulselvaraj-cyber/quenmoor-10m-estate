# Inland Treaty

Underwriting authority limits apply to the inland treaty; amounts above the limit go to a referral queue.
Finance reconciles the inland treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| tax amount | dec | 13 |
| container count | int | 5 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Finance team.
