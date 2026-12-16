# Gulf1Transit Condition

Every change to a gulf1transit condition is written to the audit table with the user id and a timestamp.
Every change to a gulf1transit condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
