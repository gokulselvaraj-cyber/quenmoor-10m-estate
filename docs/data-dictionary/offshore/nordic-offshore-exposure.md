# Nordic Offshore Exposure

Underwriting authority limits apply to the nordic offshore exposure; amounts above the limit go to a referral queue.
Finance reconciles the nordic offshore exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Operations team.
