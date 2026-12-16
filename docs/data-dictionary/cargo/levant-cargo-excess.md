# Levant Cargo Excess

Finance reconciles the levant cargo excess totals against the ledger at the end of each period.
The levant cargo excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| line count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Claims team.
