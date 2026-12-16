# Levant Offshore Port

Underwriting authority limits apply to the levant offshore port; amounts above the limit go to a referral queue.
Every change to a levant offshore port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Operations team.
