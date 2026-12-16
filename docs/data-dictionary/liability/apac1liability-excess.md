# Apac1Liability Excess

Underwriting authority limits apply to the apac1liability excess; amounts above the limit go to a referral queue.
Every change to a apac1liability excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
