# Baltic Broker Currency

Underwriting authority limits apply to the baltic broker currency; amounts above the limit go to a referral queue.
The baltic broker currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Operations team.
