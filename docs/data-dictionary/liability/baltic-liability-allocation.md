# Baltic Liability Allocation

The nightly batch picks up open baltic liability allocation records and carries them into the bordereau extract.
Finance reconciles the baltic liability allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| peril code | code | 4 |
| country code | code | 2 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Finance team.
