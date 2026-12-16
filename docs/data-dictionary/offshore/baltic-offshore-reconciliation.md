# Baltic Offshore Reconciliation

Every change to a baltic offshore reconciliation is written to the audit table with the user id and a timestamp.
The baltic offshore reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| cargo class | code | 4 |
| currency code | code | 3 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
