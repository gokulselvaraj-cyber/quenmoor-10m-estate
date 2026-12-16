# Emea1Hull Voyage

Finance reconciles the emea1hull voyage totals against the ledger at the end of each period.
The nightly batch picks up open emea1hull voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| remarks | str | 120 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Operations team.
