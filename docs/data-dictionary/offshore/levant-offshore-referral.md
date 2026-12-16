# Levant Offshore Referral

Every change to a levant offshore referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant offshore referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
