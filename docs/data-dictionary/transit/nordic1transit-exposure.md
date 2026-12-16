# Nordic1Transit Exposure

Finance reconciles the nordic1transit exposure totals against the ledger at the end of each period.
Every change to a nordic1transit exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
