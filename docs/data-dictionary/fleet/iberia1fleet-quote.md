# Iberia1Fleet Quote

Every change to a iberia1fleet quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1fleet quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Operations team.
