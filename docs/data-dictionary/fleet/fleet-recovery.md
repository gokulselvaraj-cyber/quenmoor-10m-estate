# Fleet Recovery

Finance reconciles the fleet recovery totals against the ledger at the end of each period.
The nightly batch picks up open fleet recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| created by | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Reinsurance team.
