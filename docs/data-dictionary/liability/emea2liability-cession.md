# Emea2Liability Cession

The emea2liability cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2liability cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Underwriting team.
