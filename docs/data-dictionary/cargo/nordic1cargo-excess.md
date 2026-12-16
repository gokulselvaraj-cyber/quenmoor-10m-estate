# Nordic1Cargo Excess

The nordic1cargo excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1cargo excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Operations team.
