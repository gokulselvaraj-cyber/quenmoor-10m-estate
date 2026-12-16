# Emea2Offshore Surveyor

The emea2offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2offshore surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
