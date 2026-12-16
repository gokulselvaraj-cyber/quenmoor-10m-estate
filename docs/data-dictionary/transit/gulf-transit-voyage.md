# Gulf Transit Voyage

Underwriting authority limits apply to the gulf transit voyage; amounts above the limit go to a referral queue.
Every change to a gulf transit voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| priority | int | 3 |
| port of loading | str | 5 |
| line count | int | 5 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Claims team.
