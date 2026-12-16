# Gulf1Fleet Instalment

The nightly batch picks up open gulf1fleet instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1fleet instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| status code | code | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
