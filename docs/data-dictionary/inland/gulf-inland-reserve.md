# Gulf Inland Reserve

The gulf inland reserve is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf inland reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
