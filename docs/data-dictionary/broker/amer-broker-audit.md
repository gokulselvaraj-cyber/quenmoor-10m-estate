# Amer Broker Audit

The amer broker audit is created when the broker binds cover and is closed once the final settlement is posted.
The amer broker audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| quantity | int | 9 |
| container count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| net amount | dec | 15 |

Owner: Operations team.
