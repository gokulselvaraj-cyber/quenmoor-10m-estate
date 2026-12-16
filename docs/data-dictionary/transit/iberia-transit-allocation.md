# Iberia Transit Allocation

Underwriting authority limits apply to the iberia transit allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia transit allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| insured name | str | 60 |
| priority | int | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Finance team.
