# Gulf Inland Port

Underwriting authority limits apply to the gulf inland port; amounts above the limit go to a referral queue.
Every change to a gulf inland port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Operations team.
