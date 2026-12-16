# Gulf1Cargo Statement

The gulf1cargo statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1cargo statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
