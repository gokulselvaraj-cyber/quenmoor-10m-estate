# Amer1Project Audit

Underwriting authority limits apply to the amer1project audit; amounts above the limit go to a referral queue.
Finance reconciles the amer1project audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| country code | code | 2 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Finance team.
