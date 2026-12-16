# Amer Cargo Condition

Finance reconciles the amer cargo condition totals against the ledger at the end of each period.
Every change to a amer cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cargo class | code | 4 |
| country code | code | 2 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| container count | int | 5 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
