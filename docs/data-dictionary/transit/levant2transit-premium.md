# Levant2Transit Premium

Underwriting authority limits apply to the levant2transit premium; amounts above the limit go to a referral queue.
Finance reconciles the levant2transit premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| created by | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Finance team.
