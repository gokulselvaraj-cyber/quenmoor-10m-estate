# Gulf1Reinsurance Carrier

Every change to a gulf1reinsurance carrier is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1reinsurance carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |
| settlement date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| effective date | date | 8 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| container count | int | 5 |

Owner: Finance team.
