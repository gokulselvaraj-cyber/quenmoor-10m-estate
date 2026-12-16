# Baltic Offshore Referral

The baltic offshore referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic offshore referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| created by | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
