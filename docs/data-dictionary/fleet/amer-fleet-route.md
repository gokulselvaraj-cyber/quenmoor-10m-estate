# Amer Fleet Route

The amer fleet route is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer fleet route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
