# Apac1Reinsurance Payment

The nightly batch picks up open apac1reinsurance payment records and carries them into the bordereau extract.
Every change to a apac1reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
