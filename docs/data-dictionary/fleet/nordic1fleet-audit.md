# Nordic1Fleet Audit

Underwriting authority limits apply to the nordic1fleet audit; amounts above the limit go to a referral queue.
Finance reconciles the nordic1fleet audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| created by | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
