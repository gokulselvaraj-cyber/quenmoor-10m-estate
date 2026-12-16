# Broker Binder

Underwriting authority limits apply to the broker binder; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the broker binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
