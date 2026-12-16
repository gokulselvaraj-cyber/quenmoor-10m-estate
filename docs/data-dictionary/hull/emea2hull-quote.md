# Emea2Hull Quote

Underwriting authority limits apply to the emea2hull quote; amounts above the limit go to a referral queue.
The emea2hull quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Operations team.
