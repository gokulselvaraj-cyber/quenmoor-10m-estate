# Nordic Project Incident

Every change to a nordic project incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic project incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Operations team.
