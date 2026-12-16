# Emea Storage Currency

The emea storage currency is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea storage currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Underwriting team.
