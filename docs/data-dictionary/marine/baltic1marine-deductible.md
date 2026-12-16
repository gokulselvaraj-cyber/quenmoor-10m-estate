# Baltic1Marine Deductible

The baltic1marine deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1marine deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
