# Gulf Offshore Recovery

The gulf offshore recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf offshore recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| cargo class | code | 4 |
| quantity | int | 9 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Operations team.
