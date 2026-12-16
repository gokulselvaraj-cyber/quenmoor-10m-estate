# Nordic1Transit Cancellation

The nightly batch picks up open nordic1transit cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
