# Levant2Liability Deductible

The nightly batch picks up open levant2liability deductible records and carries them into the bordereau extract.
Finance reconciles the levant2liability deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| quantity | int | 9 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Operations team.
