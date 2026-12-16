# Project Port

Underwriting authority limits apply to the project port; amounts above the limit go to a referral queue.
The project port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| effective date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |
| country code | code | 2 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |

Owner: Claims team.
