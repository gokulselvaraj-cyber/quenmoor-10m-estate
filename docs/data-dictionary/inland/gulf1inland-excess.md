# Gulf1Inland Excess

Finance reconciles the gulf1inland excess totals against the ledger at the end of each period.
The nightly batch picks up open gulf1inland excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Finance team.
