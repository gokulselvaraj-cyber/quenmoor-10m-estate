# Levant2Cargo Inspection

Underwriting authority limits apply to the levant2cargo inspection; amounts above the limit go to a referral queue.
The levant2cargo inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| currency code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
