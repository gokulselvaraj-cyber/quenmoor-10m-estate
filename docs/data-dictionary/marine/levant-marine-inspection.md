# Levant Marine Inspection

The levant marine inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant marine inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| status code | code | 3 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
