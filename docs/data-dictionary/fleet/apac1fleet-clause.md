# Apac1Fleet Clause

Underwriting authority limits apply to the apac1fleet clause; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1fleet clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| net amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |

Owner: Reinsurance team.
