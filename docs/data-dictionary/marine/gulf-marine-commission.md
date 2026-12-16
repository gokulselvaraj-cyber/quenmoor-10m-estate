# Gulf Marine Commission

Every change to a gulf marine commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf marine commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
