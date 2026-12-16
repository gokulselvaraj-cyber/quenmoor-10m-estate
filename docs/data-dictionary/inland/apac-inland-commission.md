# Apac Inland Commission

Finance reconciles the apac inland commission totals against the ledger at the end of each period.
The nightly batch picks up open apac inland commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| created by | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Claims team.
