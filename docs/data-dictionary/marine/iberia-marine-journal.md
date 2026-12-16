# Iberia Marine Journal

The iberia marine journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia marine journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Operations team.
