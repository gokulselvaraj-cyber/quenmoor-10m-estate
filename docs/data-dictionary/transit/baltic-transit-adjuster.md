# Baltic Transit Adjuster

Finance reconciles the baltic transit adjuster totals against the ledger at the end of each period.
The nightly batch picks up open baltic transit adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
