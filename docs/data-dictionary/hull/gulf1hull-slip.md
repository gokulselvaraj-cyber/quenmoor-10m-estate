# Gulf1Hull Slip

Every change to a gulf1hull slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1hull slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| effective date | date | 8 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Claims team.
