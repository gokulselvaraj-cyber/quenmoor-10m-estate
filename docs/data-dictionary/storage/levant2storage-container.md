# Levant2Storage Container

Every change to a levant2storage container is written to the audit table with the user id and a timestamp.
The levant2storage container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| currency code | code | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| created by | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| line count | int | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Operations team.
