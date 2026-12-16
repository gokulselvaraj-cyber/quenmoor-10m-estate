# Nordic Cargo Depot

Every change to a nordic cargo depot is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic cargo depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 10 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| priority | int | 3 |
| effective date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
