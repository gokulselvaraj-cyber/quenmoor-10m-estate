# Iberia1Broker Limit

The iberia1broker limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1broker limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| line count | int | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
