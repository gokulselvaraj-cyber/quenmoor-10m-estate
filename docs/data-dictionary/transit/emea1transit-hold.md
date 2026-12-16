# Emea1Transit Hold

The emea1transit hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1transit hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |

Owner: Underwriting team.
