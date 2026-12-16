# Amer1Inland Binder

Underwriting authority limits apply to the amer1inland binder; amounts above the limit go to a referral queue.
Every change to a amer1inland binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |
| created ts | ts | 26 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Claims team.
