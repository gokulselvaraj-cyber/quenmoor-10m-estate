# Baltic1Inland Excess

Every change to a baltic1inland excess is written to the audit table with the user id and a timestamp.
The baltic1inland excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Reinsurance team.
