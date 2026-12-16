# Apac Offshore Premium

Underwriting authority limits apply to the apac offshore premium; amounts above the limit go to a referral queue.
Finance reconciles the apac offshore premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Operations team.
