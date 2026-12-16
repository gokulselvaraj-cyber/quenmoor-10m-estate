# Gulf Liability Deductible

The nightly batch picks up open gulf liability deductible records and carries them into the bordereau extract.
The gulf liability deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Claims team.
