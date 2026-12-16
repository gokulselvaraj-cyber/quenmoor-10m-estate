# Apac Transit Claim

Underwriting authority limits apply to the apac transit claim; amounts above the limit go to a referral queue.
Every change to a apac transit claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Underwriting team.
