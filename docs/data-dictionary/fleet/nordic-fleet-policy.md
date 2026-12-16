# Nordic Fleet Policy

Underwriting authority limits apply to the nordic fleet policy; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic fleet policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Finance team.
