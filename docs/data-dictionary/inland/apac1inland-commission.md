# Apac1Inland Commission

Finance reconciles the apac1inland commission totals against the ledger at the end of each period.
The nightly batch picks up open apac1inland commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| container count | int | 5 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Reinsurance team.
