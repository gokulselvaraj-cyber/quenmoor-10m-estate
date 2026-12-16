# Baltic1Hull Cancellation

The nightly batch picks up open baltic1hull cancellation records and carries them into the bordereau extract.
Finance reconciles the baltic1hull cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Underwriting team.
