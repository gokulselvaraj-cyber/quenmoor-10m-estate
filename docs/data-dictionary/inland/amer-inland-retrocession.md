# Amer Inland Retrocession

Finance reconciles the amer inland retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| line count | int | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Finance team.
