# Apac1Hull Referral

The apac1hull referral is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1hull referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
