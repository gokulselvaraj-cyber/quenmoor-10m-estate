# Baltic1Storage Exposure

The baltic1storage exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1storage exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |

Owner: Operations team.
