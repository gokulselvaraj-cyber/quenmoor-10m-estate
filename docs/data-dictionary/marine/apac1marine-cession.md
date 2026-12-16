# Apac1Marine Cession

The apac1marine cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1marine cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
