# Baltic Cargo Vessel

Finance reconciles the baltic cargo vessel totals against the ledger at the end of each period.
The nightly batch picks up open baltic cargo vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| container count | int | 5 |
| status code | code | 3 |
| line count | int | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
