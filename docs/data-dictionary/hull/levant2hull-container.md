# Levant2Hull Container

Underwriting authority limits apply to the levant2hull container; amounts above the limit go to a referral queue.
Every change to a levant2hull container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Underwriting team.
