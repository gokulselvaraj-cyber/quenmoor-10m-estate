# Apac1Marine Referral

Every change to a apac1marine referral is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1marine referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| line count | int | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
