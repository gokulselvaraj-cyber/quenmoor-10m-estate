# Amer Hull Voyage

The amer hull voyage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer hull voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Claims team.
