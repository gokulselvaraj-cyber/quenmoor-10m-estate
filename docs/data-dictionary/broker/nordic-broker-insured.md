# Nordic Broker Insured

The nordic broker insured is created when the broker binds cover and is closed once the final settlement is posted.
The nordic broker insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
