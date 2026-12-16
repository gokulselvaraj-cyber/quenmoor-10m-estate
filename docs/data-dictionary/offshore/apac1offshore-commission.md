# Apac1Offshore Commission

Finance reconciles the apac1offshore commission totals against the ledger at the end of each period.
The nightly batch picks up open apac1offshore commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
