# Amer1Fleet Instalment

The nightly batch picks up open amer1fleet instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1fleet instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Operations team.
