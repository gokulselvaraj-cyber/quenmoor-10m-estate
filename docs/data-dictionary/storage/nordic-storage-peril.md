# Nordic Storage Peril

Every change to a nordic storage peril is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic storage peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
