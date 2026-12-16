# Iberia Liability Route

The iberia liability route is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Operations team.
