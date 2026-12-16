# Gulf Cargo Slip

Underwriting authority limits apply to the gulf cargo slip; amounts above the limit go to a referral queue.
Every change to a gulf cargo slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| net amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
