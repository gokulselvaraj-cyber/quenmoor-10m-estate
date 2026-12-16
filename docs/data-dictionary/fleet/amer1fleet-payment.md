# Amer1Fleet Payment

The amer1fleet payment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1fleet payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Operations team.
