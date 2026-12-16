# Emea1Inland Cancellation

Underwriting authority limits apply to the emea1inland cancellation; amounts above the limit go to a referral queue.
The emea1inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
