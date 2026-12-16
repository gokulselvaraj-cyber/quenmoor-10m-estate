# Gulf1Liability Slip

Every change to a gulf1liability slip is written to the audit table with the user id and a timestamp.
Every change to a gulf1liability slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |

Owner: Claims team.
