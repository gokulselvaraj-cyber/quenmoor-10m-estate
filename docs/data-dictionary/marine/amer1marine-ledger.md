# Amer1Marine Ledger

Finance reconciles the amer1marine ledger totals against the ledger at the end of each period.
The amer1marine ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
