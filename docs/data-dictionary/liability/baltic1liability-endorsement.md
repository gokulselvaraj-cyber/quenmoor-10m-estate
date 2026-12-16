# Baltic1Liability Endorsement

The nightly batch picks up open baltic1liability endorsement records and carries them into the bordereau extract.
Finance reconciles the baltic1liability endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| line count | int | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
