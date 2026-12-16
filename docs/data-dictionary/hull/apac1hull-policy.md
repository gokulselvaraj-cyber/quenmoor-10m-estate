# Apac1Hull Policy

Underwriting authority limits apply to the apac1hull policy; amounts above the limit go to a referral queue.
Every change to a apac1hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Underwriting team.
