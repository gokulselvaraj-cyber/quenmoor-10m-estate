# Emea Project Condition

Every change to a emea project condition is written to the audit table with the user id and a timestamp.
Every change to a emea project condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Reinsurance team.
