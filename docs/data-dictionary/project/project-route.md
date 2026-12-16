# Project Route

Every change to a project route is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the project route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| container count | int | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Claims team.
