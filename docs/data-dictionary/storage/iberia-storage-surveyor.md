# Iberia Storage Surveyor

Finance reconciles the iberia storage surveyor totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia storage surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Operations team.
