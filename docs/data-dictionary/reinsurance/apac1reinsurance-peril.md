# Apac1Reinsurance Peril

Finance reconciles the apac1reinsurance peril totals against the ledger at the end of each period.
Every change to a apac1reinsurance peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Claims team.
