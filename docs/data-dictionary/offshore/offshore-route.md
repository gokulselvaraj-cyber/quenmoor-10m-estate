# Offshore Route

The offshore route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open offshore route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| status code | code | 3 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Underwriting team.
