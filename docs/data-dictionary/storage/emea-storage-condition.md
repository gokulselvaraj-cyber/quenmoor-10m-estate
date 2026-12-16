# Emea Storage Condition

Every change to a emea storage condition is written to the audit table with the user id and a timestamp.
Every change to a emea storage condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
