# Iberia1Liability Deductible

The nightly batch picks up open iberia1liability deductible records and carries them into the bordereau extract.
The iberia1liability deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| voyage ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Finance team.
