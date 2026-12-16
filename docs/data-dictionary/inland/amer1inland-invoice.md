# Amer1Inland Invoice

The amer1inland invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1inland invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| created by | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Operations team.
