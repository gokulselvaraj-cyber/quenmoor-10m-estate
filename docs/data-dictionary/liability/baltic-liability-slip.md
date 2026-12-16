# Baltic Liability Slip

Finance reconciles the baltic liability slip totals against the ledger at the end of each period.
Every change to a baltic liability slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
