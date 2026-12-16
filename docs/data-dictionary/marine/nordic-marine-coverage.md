# Nordic Marine Coverage

The nordic marine coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic marine coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 10 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
