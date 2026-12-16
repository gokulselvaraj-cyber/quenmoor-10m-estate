# Nordic Broker Container

The nightly batch picks up open nordic broker container records and carries them into the bordereau extract.
Finance reconciles the nordic broker container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Finance team.
