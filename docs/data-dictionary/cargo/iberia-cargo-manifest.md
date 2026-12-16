# Iberia Cargo Manifest

The nightly batch picks up open iberia cargo manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia cargo manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| tax amount | dec | 13 |
| line count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.
