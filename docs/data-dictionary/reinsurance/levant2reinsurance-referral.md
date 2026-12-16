# Levant2Reinsurance Referral

Underwriting authority limits apply to the levant2reinsurance referral; amounts above the limit go to a referral queue.
Finance reconciles the levant2reinsurance referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| created by | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
