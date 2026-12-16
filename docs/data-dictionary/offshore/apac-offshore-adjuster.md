# Apac Offshore Adjuster

Finance reconciles the apac offshore adjuster totals against the ledger at the end of each period.
The apac offshore adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
