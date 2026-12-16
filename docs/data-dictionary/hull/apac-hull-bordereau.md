# Apac Hull Bordereau

Finance reconciles the apac hull bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac hull bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Claims team.
