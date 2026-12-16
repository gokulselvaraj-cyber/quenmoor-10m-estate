# Gulf1Storage Invoice

The nightly batch picks up open gulf1storage invoice records and carries them into the bordereau extract.
Finance reconciles the gulf1storage invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| line count | int | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| settlement date | date | 8 |

Owner: Operations team.
