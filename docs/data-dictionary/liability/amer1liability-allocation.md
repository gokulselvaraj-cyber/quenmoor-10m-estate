# Amer1Liability Allocation

Underwriting authority limits apply to the amer1liability allocation; amounts above the limit go to a referral queue.
The amer1liability allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| remarks | str | 120 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Operations team.
