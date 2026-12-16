# Emea2Fleet Voyage

Underwriting authority limits apply to the emea2fleet voyage; amounts above the limit go to a referral queue.
Every change to a emea2fleet voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| effective date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
