# Iberia1Liability Journal

Underwriting authority limits apply to the iberia1liability journal; amounts above the limit go to a referral queue.
The iberia1liability journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| created ts | ts | 26 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Underwriting team.
