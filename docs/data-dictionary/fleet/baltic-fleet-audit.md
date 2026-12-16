# Baltic Fleet Audit

Finance reconciles the baltic fleet audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic fleet audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Claims team.
