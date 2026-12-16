# Gulf Hull Condition

Finance reconciles the gulf hull condition totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf hull condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
