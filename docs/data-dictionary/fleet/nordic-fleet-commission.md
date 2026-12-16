# Nordic Fleet Commission

Every change to a nordic fleet commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic fleet commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| status code | code | 3 |
| country code | code | 2 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Claims team.
