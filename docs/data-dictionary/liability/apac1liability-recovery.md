# Apac1Liability Recovery

Finance reconciles the apac1liability recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1liability recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Finance team.
