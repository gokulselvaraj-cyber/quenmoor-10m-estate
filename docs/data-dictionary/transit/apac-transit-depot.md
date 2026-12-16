# Apac Transit Depot

The apac transit depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac transit depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| effective date | date | 8 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| container count | int | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Claims team.
