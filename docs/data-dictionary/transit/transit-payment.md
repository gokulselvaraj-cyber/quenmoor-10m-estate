# Transit Payment

Finance reconciles the transit payment totals against the ledger at the end of each period.
The nightly batch picks up open transit payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
