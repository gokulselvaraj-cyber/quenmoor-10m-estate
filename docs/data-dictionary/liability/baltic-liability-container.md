# Baltic Liability Container

Finance reconciles the baltic liability container totals against the ledger at the end of each period.
The nightly batch picks up open baltic liability container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| vessel name | str | 40 |
| cargo class | code | 4 |

Owner: Reinsurance team.
