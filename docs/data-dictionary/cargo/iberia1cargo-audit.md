# Iberia1Cargo Audit

Underwriting authority limits apply to the iberia1cargo audit; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1cargo audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Finance team.
