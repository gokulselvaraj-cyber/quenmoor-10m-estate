# Apac1Broker Deductible

Finance reconciles the apac1broker deductible totals against the ledger at the end of each period.
Every change to a apac1broker deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| cargo class | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
