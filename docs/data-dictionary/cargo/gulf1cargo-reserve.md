# Gulf1Cargo Reserve

Every change to a gulf1cargo reserve is written to the audit table with the user id and a timestamp.
The gulf1cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| created by | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Operations team.
