# Nordic1Liability Condition

The nightly batch picks up open nordic1liability condition records and carries them into the bordereau extract.
The nordic1liability condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| country code | code | 2 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Operations team.
