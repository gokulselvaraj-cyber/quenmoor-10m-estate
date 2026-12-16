# Emea Liability Renewal

Every change to a emea liability renewal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea liability renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| remarks | str | 120 |
| status code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Operations team.
