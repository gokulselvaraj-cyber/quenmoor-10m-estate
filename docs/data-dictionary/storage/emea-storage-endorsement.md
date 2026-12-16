# Emea Storage Endorsement

Every change to a emea storage endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea storage endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Finance team.
