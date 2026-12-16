# Gulf1Transit Excess

Finance reconciles the gulf1transit excess totals against the ledger at the end of each period.
The nightly batch picks up open gulf1transit excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Finance team.
