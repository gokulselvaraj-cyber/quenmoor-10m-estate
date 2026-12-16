# Emea Reinsurance Instalment

The emea reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea reinsurance instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
