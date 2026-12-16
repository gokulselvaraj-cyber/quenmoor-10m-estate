# Apac1Marine Warranty

The apac1marine warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1marine warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Finance team.
