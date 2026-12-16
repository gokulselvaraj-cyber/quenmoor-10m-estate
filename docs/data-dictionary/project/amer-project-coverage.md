# Amer Project Coverage

Underwriting authority limits apply to the amer project coverage; amounts above the limit go to a referral queue.
The amer project coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 10 |
| priority | int | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
