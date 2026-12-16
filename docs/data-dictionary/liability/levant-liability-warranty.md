# Levant Liability Warranty

Underwriting authority limits apply to the levant liability warranty; amounts above the limit go to a referral queue.
Every change to a levant liability warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| line count | int | 5 |
| created ts | ts | 26 |

Owner: Operations team.
