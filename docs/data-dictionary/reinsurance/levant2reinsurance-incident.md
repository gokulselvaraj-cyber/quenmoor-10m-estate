# Levant2Reinsurance Incident

Underwriting authority limits apply to the levant2reinsurance incident; amounts above the limit go to a referral queue.
Finance reconciles the levant2reinsurance incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |

Owner: Claims team.
