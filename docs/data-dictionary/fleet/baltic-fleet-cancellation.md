# Baltic Fleet Cancellation

Underwriting authority limits apply to the baltic fleet cancellation; amounts above the limit go to a referral queue.
Every change to a baltic fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| insured name | str | 60 |
| created ts | ts | 26 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Operations team.
