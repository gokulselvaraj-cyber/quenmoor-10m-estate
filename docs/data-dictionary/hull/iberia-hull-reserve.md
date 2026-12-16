# Iberia Hull Reserve

The iberia hull reserve is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia hull reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| effective date | date | 8 |
| country code | code | 2 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
