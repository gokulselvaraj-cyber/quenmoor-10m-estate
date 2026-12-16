# Baltic Cargo Inspection

The baltic cargo inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic cargo inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
