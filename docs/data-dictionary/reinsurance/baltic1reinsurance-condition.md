# Baltic1Reinsurance Condition

The baltic1reinsurance condition is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1reinsurance condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| container count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Claims team.
