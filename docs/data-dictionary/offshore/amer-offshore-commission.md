# Amer Offshore Commission

Finance reconciles the amer offshore commission totals against the ledger at the end of each period.
The nightly batch picks up open amer offshore commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Finance team.
