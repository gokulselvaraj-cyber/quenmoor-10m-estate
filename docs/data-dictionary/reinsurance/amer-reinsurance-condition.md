# Amer Reinsurance Condition

The nightly batch picks up open amer reinsurance condition records and carries them into the bordereau extract.
The amer reinsurance condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Finance team.
