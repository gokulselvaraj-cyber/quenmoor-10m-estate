# Levant Transit Commission

The nightly batch picks up open levant transit commission records and carries them into the bordereau extract.
Finance reconciles the levant transit commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |

Owner: Finance team.
