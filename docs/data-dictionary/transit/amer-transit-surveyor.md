# Amer Transit Surveyor

Underwriting authority limits apply to the amer transit surveyor; amounts above the limit go to a referral queue.
The nightly batch picks up open amer transit surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Operations team.
