# Liability Renewal

Underwriting authority limits apply to the liability renewal; amounts above the limit go to a referral queue.
The liability renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| container count | int | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| currency code | code | 3 |

Owner: Operations team.
