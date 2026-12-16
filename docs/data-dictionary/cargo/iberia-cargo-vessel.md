# Iberia Cargo Vessel

The iberia cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Operations team.
