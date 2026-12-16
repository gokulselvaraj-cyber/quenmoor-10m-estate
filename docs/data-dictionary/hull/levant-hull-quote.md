# Levant Hull Quote

Every change to a levant hull quote is written to the audit table with the user id and a timestamp.
The levant hull quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Claims team.
