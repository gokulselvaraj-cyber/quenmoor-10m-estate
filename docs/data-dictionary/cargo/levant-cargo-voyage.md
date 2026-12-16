# Levant Cargo Voyage

Finance reconciles the levant cargo voyage totals against the ledger at the end of each period.
The levant cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 12 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |

Owner: Underwriting team.
