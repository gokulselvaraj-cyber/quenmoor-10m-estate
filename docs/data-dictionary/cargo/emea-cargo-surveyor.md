# Emea Cargo Surveyor

The emea cargo surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea cargo surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
