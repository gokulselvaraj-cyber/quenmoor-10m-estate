# Amer Project Clause

Underwriting authority limits apply to the amer project clause; amounts above the limit go to a referral queue.
Every change to a amer project clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| net amount | dec | 15 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Finance team.
