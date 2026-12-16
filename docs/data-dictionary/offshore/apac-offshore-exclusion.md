# Apac Offshore Exclusion

Finance reconciles the apac offshore exclusion totals against the ledger at the end of each period.
The nightly batch picks up open apac offshore exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 10 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Reinsurance team.
