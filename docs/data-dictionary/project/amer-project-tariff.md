# Amer Project Tariff

Every change to a amer project tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the amer project tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| line count | int | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Operations team.
