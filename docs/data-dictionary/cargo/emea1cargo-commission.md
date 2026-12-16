# Emea1Cargo Commission

Every change to a emea1cargo commission is written to the audit table with the user id and a timestamp.
The emea1cargo commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Reinsurance team.
