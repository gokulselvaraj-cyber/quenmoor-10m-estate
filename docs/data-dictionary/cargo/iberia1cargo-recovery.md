# Iberia1Cargo Recovery

The nightly batch picks up open iberia1cargo recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1cargo recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |

Owner: Operations team.
