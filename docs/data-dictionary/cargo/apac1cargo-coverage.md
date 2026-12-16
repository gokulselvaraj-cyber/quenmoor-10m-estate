# Apac1Cargo Coverage

The nightly batch picks up open apac1cargo coverage records and carries them into the bordereau extract.
Finance reconciles the apac1cargo coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Reinsurance team.
