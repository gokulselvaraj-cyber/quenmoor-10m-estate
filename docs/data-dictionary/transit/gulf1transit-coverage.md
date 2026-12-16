# Gulf1Transit Coverage

Underwriting authority limits apply to the gulf1transit coverage; amounts above the limit go to a referral queue.
Every change to a gulf1transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Underwriting team.
