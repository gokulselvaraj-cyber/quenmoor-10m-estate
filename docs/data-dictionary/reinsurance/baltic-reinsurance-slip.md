# Baltic Reinsurance Slip

Underwriting authority limits apply to the baltic reinsurance slip; amounts above the limit go to a referral queue.
The baltic reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Underwriting team.
