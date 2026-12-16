# Levant Hull Referral

The levant hull referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant hull referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |

Owner: Claims team.
