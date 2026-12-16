# Apac1Offshore Manifest

The apac1offshore manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1offshore manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
