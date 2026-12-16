# Emea2Liability Journal

The emea2liability journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2liability journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| insured name | str | 60 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| country code | code | 2 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
