# Nordic1Transit Policy

Underwriting authority limits apply to the nordic1transit policy; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1transit policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| status code | code | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
