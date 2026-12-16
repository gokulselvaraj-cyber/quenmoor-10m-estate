# Nordic Offshore Claim

The nordic offshore claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic offshore claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 10 |
| priority | int | 3 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Underwriting team.
