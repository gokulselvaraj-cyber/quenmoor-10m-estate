# Amer Storage Policy

The amer storage policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer storage policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
