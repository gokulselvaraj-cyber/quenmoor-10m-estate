# Levant Broker Route

The levant broker route is created when the broker binds cover and is closed once the final settlement is posted.
The levant broker route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
