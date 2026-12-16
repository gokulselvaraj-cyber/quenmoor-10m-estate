# Apac1Reinsurance Exposure

Every change to a apac1reinsurance exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1reinsurance exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
