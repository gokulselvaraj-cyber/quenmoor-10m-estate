# Baltic Project Exclusion

The nightly batch picks up open baltic project exclusion records and carries them into the bordereau extract.
Finance reconciles the baltic project exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Operations team.
