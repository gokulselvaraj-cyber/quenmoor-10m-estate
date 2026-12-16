# Nordic1Fleet Endorsement

The nightly batch picks up open nordic1fleet endorsement records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| container count | int | 5 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
