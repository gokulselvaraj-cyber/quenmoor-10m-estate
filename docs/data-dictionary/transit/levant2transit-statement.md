# Levant2Transit Statement

Underwriting authority limits apply to the levant2transit statement; amounts above the limit go to a referral queue.
Finance reconciles the levant2transit statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
