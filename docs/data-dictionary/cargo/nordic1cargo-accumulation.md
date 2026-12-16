# Nordic1Cargo Accumulation

Underwriting authority limits apply to the nordic1cargo accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1cargo accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Operations team.
