# Apac1Marine Settlement

Every change to a apac1marine settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1marine settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Underwriting team.
