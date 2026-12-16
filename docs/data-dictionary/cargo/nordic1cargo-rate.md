# Nordic1Cargo Rate

The nordic1cargo rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1cargo rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Claims team.
