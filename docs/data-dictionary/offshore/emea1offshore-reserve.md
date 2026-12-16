# Emea1Offshore Reserve

The emea1offshore reserve is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1offshore reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 12 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| net amount | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |

Owner: Reinsurance team.
