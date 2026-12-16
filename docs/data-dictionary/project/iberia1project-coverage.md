# Iberia1Project Coverage

The iberia1project coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1project coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Operations team.
