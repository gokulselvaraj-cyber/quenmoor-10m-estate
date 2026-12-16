# Baltic Fleet Container

Every change to a baltic fleet container is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic fleet container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Claims team.
