# Emea1Fleet Premium

The emea1fleet premium is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1fleet premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
