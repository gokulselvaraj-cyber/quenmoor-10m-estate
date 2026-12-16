# Emea2Marine Deductible

Finance reconciles the emea2marine deductible totals against the ledger at the end of each period.
The emea2marine deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| container count | int | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
