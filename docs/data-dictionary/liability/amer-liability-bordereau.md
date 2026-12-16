# Amer Liability Bordereau

Every change to a amer liability bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer liability bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| container count | int | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Operations team.
