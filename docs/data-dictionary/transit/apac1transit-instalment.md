# Apac1Transit Instalment

The nightly batch picks up open apac1transit instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1transit instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Operations team.
