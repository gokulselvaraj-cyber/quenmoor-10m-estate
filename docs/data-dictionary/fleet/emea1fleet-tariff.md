# Emea1Fleet Tariff

The emea1fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1fleet tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
