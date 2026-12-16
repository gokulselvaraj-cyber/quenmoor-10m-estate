# Gulf1Marine Adjuster

Underwriting authority limits apply to the gulf1marine adjuster; amounts above the limit go to a referral queue.
Every change to a gulf1marine adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Operations team.
