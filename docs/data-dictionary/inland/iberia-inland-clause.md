# Iberia Inland Clause

The nightly batch picks up open iberia inland clause records and carries them into the bordereau extract.
Finance reconciles the iberia inland clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
