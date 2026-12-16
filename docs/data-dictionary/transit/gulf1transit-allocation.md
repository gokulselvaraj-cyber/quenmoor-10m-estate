# Gulf1Transit Allocation

Underwriting authority limits apply to the gulf1transit allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1transit allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Finance team.
