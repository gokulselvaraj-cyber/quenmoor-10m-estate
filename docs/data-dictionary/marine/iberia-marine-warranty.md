# Iberia Marine Warranty

Underwriting authority limits apply to the iberia marine warranty; amounts above the limit go to a referral queue.
Every change to a iberia marine warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| contact email | str | 80 |
| quantity | int | 9 |

Owner: Claims team.
