# Iberia Cargo Deductible

The nightly batch picks up open iberia cargo deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia cargo deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| created by | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| contact email | str | 80 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
