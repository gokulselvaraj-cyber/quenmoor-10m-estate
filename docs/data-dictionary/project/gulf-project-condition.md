# Gulf Project Condition

Every change to a gulf project condition is written to the audit table with the user id and a timestamp.
Every change to a gulf project condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| insured name | str | 60 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
