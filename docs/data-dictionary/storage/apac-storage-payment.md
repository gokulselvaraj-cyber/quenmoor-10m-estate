# Apac Storage Payment

The apac storage payment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac storage payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| cargo class | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
