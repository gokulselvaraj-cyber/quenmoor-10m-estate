# Emea1Offshore Binder

The nightly batch picks up open emea1offshore binder records and carries them into the bordereau extract.
Finance reconciles the emea1offshore binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
