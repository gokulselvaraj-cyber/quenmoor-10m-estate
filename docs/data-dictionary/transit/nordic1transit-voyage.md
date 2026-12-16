# Nordic1Transit Voyage

The nightly batch picks up open nordic1transit voyage records and carries them into the bordereau extract.
Finance reconciles the nordic1transit voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
