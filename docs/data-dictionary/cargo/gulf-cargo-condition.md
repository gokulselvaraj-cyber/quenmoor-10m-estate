# Gulf Cargo Condition

Underwriting authority limits apply to the gulf cargo condition; amounts above the limit go to a referral queue.
Every change to a gulf cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |

Owner: Operations team.
