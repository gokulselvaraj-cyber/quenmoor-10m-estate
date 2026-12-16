# Amer Offshore Limit

Underwriting authority limits apply to the amer offshore limit; amounts above the limit go to a referral queue.
The amer offshore limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| country code | code | 2 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Operations team.
