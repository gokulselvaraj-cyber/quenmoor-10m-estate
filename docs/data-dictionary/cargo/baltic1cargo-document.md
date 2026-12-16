# Baltic1Cargo Document

Underwriting authority limits apply to the baltic1cargo document; amounts above the limit go to a referral queue.
Finance reconciles the baltic1cargo document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Claims team.
