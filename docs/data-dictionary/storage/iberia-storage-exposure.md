# Iberia Storage Exposure

Underwriting authority limits apply to the iberia storage exposure; amounts above the limit go to a referral queue.
The iberia storage exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Operations team.
