# Nordic1Broker Peril

The nightly batch picks up open nordic1broker peril records and carries them into the bordereau extract.
Finance reconciles the nordic1broker peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| vessel name | str | 40 |

Owner: Underwriting team.
