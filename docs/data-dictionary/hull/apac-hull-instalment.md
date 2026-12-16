# Apac Hull Instalment

Every change to a apac hull instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac hull instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| created ts | ts | 26 |
| status code | code | 3 |
| container count | int | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Underwriting team.
