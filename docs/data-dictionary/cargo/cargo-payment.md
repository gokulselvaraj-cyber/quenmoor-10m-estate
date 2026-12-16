# Cargo Payment

Finance reconciles the cargo payment totals against the ledger at the end of each period.
Finance reconciles the cargo payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Claims team.
