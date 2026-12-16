# Levant Inland Bordereau

Underwriting authority limits apply to the levant inland bordereau; amounts above the limit go to a referral queue.
Finance reconciles the levant inland bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Finance team.
