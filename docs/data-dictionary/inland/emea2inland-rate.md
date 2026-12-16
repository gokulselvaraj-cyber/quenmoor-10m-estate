# Emea2Inland Rate

Finance reconciles the emea2inland rate totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2inland rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| priority | int | 3 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.
