# Gulf1Fleet Statement

Every change to a gulf1fleet statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1fleet statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
