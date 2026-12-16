# Gulf Marine Excess

Underwriting authority limits apply to the gulf marine excess; amounts above the limit go to a referral queue.
The gulf marine excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Finance team.
