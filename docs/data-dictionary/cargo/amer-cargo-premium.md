# Amer Cargo Premium

The amer cargo premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer cargo premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Operations team.
