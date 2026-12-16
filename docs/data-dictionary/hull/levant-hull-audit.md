# Levant Hull Audit

Underwriting authority limits apply to the levant hull audit; amounts above the limit go to a referral queue.
Finance reconciles the levant hull audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| country code | code | 2 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Operations team.
