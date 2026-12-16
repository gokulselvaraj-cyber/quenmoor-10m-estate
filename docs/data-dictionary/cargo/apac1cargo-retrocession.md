# Apac1Cargo Retrocession

Underwriting authority limits apply to the apac1cargo retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1cargo retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Finance team.
