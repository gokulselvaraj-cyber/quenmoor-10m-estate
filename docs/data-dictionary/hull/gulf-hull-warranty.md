# Gulf Hull Warranty

Every change to a gulf hull warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| created by | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Operations team.
