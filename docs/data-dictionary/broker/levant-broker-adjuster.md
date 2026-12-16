# Levant Broker Adjuster

The levant broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant broker adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| remarks | str | 120 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Finance team.
