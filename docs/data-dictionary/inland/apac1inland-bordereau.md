# Apac1Inland Bordereau

Underwriting authority limits apply to the apac1inland bordereau; amounts above the limit go to a referral queue.
Every change to a apac1inland bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
