# Emea Cargo Vessel

Finance reconciles the emea cargo vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| priority | int | 3 |
| container count | int | 5 |
| status code | code | 3 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Reinsurance team.
