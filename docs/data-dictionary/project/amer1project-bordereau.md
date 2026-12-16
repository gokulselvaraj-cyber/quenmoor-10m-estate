# Amer1Project Bordereau

The amer1project bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1project bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Underwriting team.
