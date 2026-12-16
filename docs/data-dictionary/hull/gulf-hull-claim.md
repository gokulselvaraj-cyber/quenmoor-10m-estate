# Gulf Hull Claim

The gulf hull claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf hull claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| effective date | date | 8 |
| expiry date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Finance team.
