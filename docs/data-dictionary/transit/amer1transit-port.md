# Amer1Transit Port

Underwriting authority limits apply to the amer1transit port; amounts above the limit go to a referral queue.
Every change to a amer1transit port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 16 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Claims team.
