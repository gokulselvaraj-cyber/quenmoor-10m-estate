# Iberia1Hull Accumulation

The iberia1hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1hull accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Claims team.
