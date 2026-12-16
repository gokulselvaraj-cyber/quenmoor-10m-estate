# Apac Transit Invoice

The apac transit invoice is created when the broker binds cover and is closed once the final settlement is posted.
The apac transit invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
