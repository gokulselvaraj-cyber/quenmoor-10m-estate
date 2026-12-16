# Nordic Offshore Insured

Underwriting authority limits apply to the nordic offshore insured; amounts above the limit go to a referral queue.
The nordic offshore insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created by | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Operations team.
