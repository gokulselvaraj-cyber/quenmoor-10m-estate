# Nordic Liability Audit

Every change to a nordic liability audit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic liability audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Finance team.
