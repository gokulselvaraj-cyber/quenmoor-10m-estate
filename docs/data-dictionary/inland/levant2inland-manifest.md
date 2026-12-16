# Levant2Inland Manifest

Underwriting authority limits apply to the levant2inland manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2inland manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| status code | code | 3 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| remarks | str | 120 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Finance team.
