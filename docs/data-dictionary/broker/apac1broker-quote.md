# Apac1Broker Quote

Every change to a apac1broker quote is written to the audit table with the user id and a timestamp.
Every change to a apac1broker quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| priority | int | 3 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
