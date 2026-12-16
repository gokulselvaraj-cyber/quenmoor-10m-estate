# Baltic Fleet Recovery

Every change to a baltic fleet recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic fleet recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Operations team.
