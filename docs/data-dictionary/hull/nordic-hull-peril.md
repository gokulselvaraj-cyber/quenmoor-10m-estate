# Nordic Hull Peril

The nightly batch picks up open nordic hull peril records and carries them into the bordereau extract.
Finance reconciles the nordic hull peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Finance team.
