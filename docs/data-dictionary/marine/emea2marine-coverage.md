# Emea2Marine Coverage

Every change to a emea2marine coverage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2marine coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
