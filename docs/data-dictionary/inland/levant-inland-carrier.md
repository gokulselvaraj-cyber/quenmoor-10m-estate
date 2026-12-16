# Levant Inland Carrier

The nightly batch picks up open levant inland carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant inland carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
