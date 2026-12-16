# Apac Fleet Invoice

The apac fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac fleet invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Finance team.
