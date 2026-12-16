# Baltic Storage Recovery

Every change to a baltic storage recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic storage recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
