# Apac1Marine Retrocession

Every change to a apac1marine retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1marine retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Underwriting team.
