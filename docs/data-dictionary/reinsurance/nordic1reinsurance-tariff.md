# Nordic1Reinsurance Tariff

Finance reconciles the nordic1reinsurance tariff totals against the ledger at the end of each period.
Every change to a nordic1reinsurance tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
