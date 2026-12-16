# Levant Fleet Referral

Underwriting authority limits apply to the levant fleet referral; amounts above the limit go to a referral queue.
Every change to a levant fleet referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| expiry date | date | 8 |
| peril code | code | 4 |
| effective date | date | 8 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Underwriting team.
