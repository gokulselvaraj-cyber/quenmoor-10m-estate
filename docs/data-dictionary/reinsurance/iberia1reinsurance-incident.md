# Iberia1Reinsurance Incident

Underwriting authority limits apply to the iberia1reinsurance incident; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1reinsurance incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| container count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Finance team.
