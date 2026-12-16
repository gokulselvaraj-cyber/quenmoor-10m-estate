# Iberia Offshore Quote

The iberia offshore quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia offshore quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| priority | int | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Operations team.
