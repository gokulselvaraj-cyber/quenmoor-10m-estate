# Nordic Hull Journal

Finance reconciles the nordic hull journal totals against the ledger at the end of each period.
The nightly batch picks up open nordic hull journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
