# Iberia Hull Accumulation

Finance reconciles the iberia hull accumulation totals against the ledger at the end of each period.
Every change to a iberia hull accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| priority | int | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
