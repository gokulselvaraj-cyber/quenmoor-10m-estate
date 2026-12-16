# Gulf1Cargo Audit

Underwriting authority limits apply to the gulf1cargo audit; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1cargo audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Finance team.
