# Gulf Transit Rate

Every change to a gulf transit rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf transit rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Claims team.
