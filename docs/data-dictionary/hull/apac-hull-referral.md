# Apac Hull Referral

Finance reconciles the apac hull referral totals against the ledger at the end of each period.
Every change to a apac hull referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| country code | code | 2 |
| port of loading | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
