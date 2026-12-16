# Nordic Inland Referral

Underwriting authority limits apply to the nordic inland referral; amounts above the limit go to a referral queue.
Finance reconciles the nordic inland referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |

Owner: Claims team.
