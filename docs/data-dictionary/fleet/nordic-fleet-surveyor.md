# Nordic Fleet Surveyor

Every change to a nordic fleet surveyor is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic fleet surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Operations team.
