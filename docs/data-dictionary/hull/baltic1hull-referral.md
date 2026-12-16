# Baltic1Hull Referral

Finance reconciles the baltic1hull referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1hull referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Claims team.
