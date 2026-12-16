# Levant Broker Inspection

Finance reconciles the levant broker inspection totals against the ledger at the end of each period.
The nightly batch picks up open levant broker inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Finance team.
