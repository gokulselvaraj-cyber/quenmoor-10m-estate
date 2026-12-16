# Levant Marine Payment

Every change to a levant marine payment is written to the audit table with the user id and a timestamp.
The levant marine payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Reinsurance team.
