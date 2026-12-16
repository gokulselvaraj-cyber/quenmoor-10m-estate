# Apac1Fleet Certificate

Every change to a apac1fleet certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1fleet certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
