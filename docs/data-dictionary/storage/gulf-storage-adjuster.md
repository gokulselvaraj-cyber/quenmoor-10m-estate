# Gulf Storage Adjuster

Underwriting authority limits apply to the gulf storage adjuster; amounts above the limit go to a referral queue.
The gulf storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Finance team.
