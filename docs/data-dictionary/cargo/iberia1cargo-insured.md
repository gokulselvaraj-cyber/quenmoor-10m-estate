# Iberia1Cargo Insured

Underwriting authority limits apply to the iberia1cargo insured; amounts above the limit go to a referral queue.
The iberia1cargo insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
