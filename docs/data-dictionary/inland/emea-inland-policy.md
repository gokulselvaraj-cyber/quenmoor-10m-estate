# Emea Inland Policy

The emea inland policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea inland policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Underwriting team.
