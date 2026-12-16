# Levant2Hull Referral

The levant2hull referral is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2hull referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
