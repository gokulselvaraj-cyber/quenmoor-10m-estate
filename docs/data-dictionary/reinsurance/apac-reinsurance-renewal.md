# Apac Reinsurance Renewal

The nightly batch picks up open apac reinsurance renewal records and carries them into the bordereau extract.
The apac reinsurance renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| quantity | int | 9 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Finance team.
