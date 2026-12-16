# Gulf Hull Clause

The nightly batch picks up open gulf hull clause records and carries them into the bordereau extract.
Finance reconciles the gulf hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| quantity | int | 9 |
| peril code | code | 4 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
