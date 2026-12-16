# Baltic Cargo Tariff

Finance reconciles the baltic cargo tariff totals against the ledger at the end of each period.
The nightly batch picks up open baltic cargo tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| container count | int | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Finance team.
