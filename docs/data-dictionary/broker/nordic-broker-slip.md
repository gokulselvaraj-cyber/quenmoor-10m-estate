# Nordic Broker Slip

Finance reconciles the nordic broker slip totals against the ledger at the end of each period.
Finance reconciles the nordic broker slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |
| status code | code | 3 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Claims team.
