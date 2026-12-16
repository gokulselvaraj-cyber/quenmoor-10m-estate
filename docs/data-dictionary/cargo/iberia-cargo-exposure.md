# Iberia Cargo Exposure

Every change to a iberia cargo exposure is written to the audit table with the user id and a timestamp.
The iberia cargo exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Finance team.
