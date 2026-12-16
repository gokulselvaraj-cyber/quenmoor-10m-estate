# Gulf Inland Manifest

The nightly batch picks up open gulf inland manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf inland manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
