# Emea Marine Limit

Finance reconciles the emea marine limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea marine limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| peril code | code | 4 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| quantity | int | 9 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Operations team.
