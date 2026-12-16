# Levant Storage Voyage

Underwriting authority limits apply to the levant storage voyage; amounts above the limit go to a referral queue.
Every change to a levant storage voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| remarks | str | 120 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Finance team.
