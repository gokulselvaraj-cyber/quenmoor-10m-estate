# Iberia1Cargo Incident

Underwriting authority limits apply to the iberia1cargo incident; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
