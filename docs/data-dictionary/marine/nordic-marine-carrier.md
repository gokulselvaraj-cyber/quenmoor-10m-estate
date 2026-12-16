# Nordic Marine Carrier

Finance reconciles the nordic marine carrier totals against the ledger at the end of each period.
The nightly batch picks up open nordic marine carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |

Owner: Claims team.
