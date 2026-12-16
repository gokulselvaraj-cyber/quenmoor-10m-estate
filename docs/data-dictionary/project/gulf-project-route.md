# Gulf Project Route

Every change to a gulf project route is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf project route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.
