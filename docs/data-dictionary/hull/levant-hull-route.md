# Levant Hull Route

Underwriting authority limits apply to the levant hull route; amounts above the limit go to a referral queue.
The levant hull route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Reinsurance team.
