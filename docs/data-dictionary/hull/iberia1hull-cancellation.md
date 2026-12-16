# Iberia1Hull Cancellation

Underwriting authority limits apply to the iberia1hull cancellation; amounts above the limit go to a referral queue.
The iberia1hull cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |
| line count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
