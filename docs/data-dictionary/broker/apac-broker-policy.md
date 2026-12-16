# Apac Broker Policy

Underwriting authority limits apply to the apac broker policy; amounts above the limit go to a referral queue.
The apac broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Finance team.
