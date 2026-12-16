# Apac1Broker Exposure

Every change to a apac1broker exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1broker exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
