# Emea1Inland Inspection

Every change to a emea1inland inspection is written to the audit table with the user id and a timestamp.
The emea1inland inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| created by | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Finance team.
