# Apac1Offshore Referral

Finance reconciles the apac1offshore referral totals against the ledger at the end of each period.
Every change to a apac1offshore referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| port of loading | str | 5 |
| status code | code | 3 |
| line count | int | 5 |
| peril code | code | 4 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
