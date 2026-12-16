# Amer1Cargo Deductible

The amer1cargo deductible is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1cargo deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Finance team.
