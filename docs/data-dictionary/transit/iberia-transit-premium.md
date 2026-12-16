# Iberia Transit Premium

The nightly batch picks up open iberia transit premium records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia transit premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Underwriting team.
