# Amer Hull Reserve

The nightly batch picks up open amer hull reserve records and carries them into the bordereau extract.
The amer hull reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| quantity | int | 9 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.
