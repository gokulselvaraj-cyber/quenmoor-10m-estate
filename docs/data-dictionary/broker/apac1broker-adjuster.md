# Apac1Broker Adjuster

Underwriting authority limits apply to the apac1broker adjuster; amounts above the limit go to a referral queue.
The apac1broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Underwriting team.
