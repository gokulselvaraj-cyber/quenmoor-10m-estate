# Apac1Fleet Endorsement

Underwriting authority limits apply to the apac1fleet endorsement; amounts above the limit go to a referral queue.
Finance reconciles the apac1fleet endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| sum insured | dec | 15 |

Owner: Operations team.
