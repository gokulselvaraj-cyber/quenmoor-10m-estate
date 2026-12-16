# Iberia Offshore Cancellation

Underwriting authority limits apply to the iberia offshore cancellation; amounts above the limit go to a referral queue.
The iberia offshore cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| status code | code | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
