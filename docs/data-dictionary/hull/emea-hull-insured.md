# Emea Hull Insured

Underwriting authority limits apply to the emea hull insured; amounts above the limit go to a referral queue.
The nightly batch picks up open emea hull insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Finance team.
