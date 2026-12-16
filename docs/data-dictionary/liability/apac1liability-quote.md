# Apac1Liability Quote

The apac1liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1liability quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| contact email | str | 80 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
