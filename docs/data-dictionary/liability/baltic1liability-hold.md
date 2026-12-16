# Baltic1Liability Hold

Underwriting authority limits apply to the baltic1liability hold; amounts above the limit go to a referral queue.
Every change to a baltic1liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| contact email | str | 80 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Claims team.
