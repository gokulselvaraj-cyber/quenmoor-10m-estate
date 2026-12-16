# Emea2Inland Accumulation

The emea2inland accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2inland accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Finance team.
