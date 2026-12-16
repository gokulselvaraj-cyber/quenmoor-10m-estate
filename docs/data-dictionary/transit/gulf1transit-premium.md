# Gulf1Transit Premium

The nightly batch picks up open gulf1transit premium records and carries them into the bordereau extract.
Finance reconciles the gulf1transit premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| created by | str | 12 |
| quantity | int | 9 |
| peril code | code | 4 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
