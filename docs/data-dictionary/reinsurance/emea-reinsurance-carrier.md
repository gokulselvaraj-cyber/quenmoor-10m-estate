# Emea Reinsurance Carrier

The emea reinsurance carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Finance team.
