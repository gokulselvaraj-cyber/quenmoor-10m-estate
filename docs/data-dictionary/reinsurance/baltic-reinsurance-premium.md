# Baltic Reinsurance Premium

Finance reconciles the baltic reinsurance premium totals against the ledger at the end of each period.
The nightly batch picks up open baltic reinsurance premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
