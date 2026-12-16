# Apac1Hull Endorsement

Every change to a apac1hull endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1hull endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| status code | code | 3 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| quantity | int | 9 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
