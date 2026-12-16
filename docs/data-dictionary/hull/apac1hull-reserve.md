# Apac1Hull Reserve

Finance reconciles the apac1hull reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1hull reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| created by | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Operations team.
