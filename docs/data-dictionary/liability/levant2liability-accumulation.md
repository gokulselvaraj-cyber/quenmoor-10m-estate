# Levant2Liability Accumulation

Underwriting authority limits apply to the levant2liability accumulation; amounts above the limit go to a referral queue.
Finance reconciles the levant2liability accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 16 |
| created by | str | 12 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| country code | code | 2 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.
