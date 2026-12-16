# Amer1Hull Surveyor

Every change to a amer1hull surveyor is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1hull surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
