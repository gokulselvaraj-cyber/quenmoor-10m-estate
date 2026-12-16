# Emea2Cargo Rate

The nightly batch picks up open emea2cargo rate records and carries them into the bordereau extract.
Finance reconciles the emea2cargo rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| cargo class | code | 4 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Finance team.
