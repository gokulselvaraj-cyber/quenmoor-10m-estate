# Storage Lineslip

Every change to a storage lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the storage lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| line count | int | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
