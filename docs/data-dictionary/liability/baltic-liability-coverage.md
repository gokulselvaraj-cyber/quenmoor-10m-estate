# Baltic Liability Coverage

The nightly batch picks up open baltic liability coverage records and carries them into the bordereau extract.
Finance reconciles the baltic liability coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Claims team.
