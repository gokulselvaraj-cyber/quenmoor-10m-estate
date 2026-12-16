# Amer1Offshore Route

Underwriting authority limits apply to the amer1offshore route; amounts above the limit go to a referral queue.
Every change to a amer1offshore route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| broker ref | str | 14 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Underwriting team.
