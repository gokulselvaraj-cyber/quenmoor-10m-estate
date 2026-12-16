# Levant Cargo Instalment

The levant cargo instalment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Operations team.
