# Amer Cargo Peril

Finance reconciles the amer cargo peril totals against the ledger at the end of each period.
The amer cargo peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Underwriting team.
