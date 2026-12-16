# Iberia Inland Excess

Finance reconciles the iberia inland excess totals against the ledger at the end of each period.
The nightly batch picks up open iberia inland excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Reinsurance team.
