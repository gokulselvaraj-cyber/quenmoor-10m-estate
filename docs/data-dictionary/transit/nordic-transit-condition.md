# Nordic Transit Condition

The nordic transit condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic transit condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
