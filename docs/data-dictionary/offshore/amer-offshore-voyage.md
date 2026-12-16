# Amer Offshore Voyage

The amer offshore voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer offshore voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Underwriting team.
