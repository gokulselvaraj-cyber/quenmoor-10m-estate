# Levant2Storage Payment

Underwriting authority limits apply to the levant2storage payment; amounts above the limit go to a referral queue.
Every change to a levant2storage payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Reinsurance team.
