# Apac Hull Exclusion

Underwriting authority limits apply to the apac hull exclusion; amounts above the limit go to a referral queue.
Finance reconciles the apac hull exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 16 |
| country code | code | 2 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Claims team.
