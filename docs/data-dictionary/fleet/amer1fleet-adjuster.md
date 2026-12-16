# Amer1Fleet Adjuster

The amer1fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1fleet adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 16 |
| remarks | str | 120 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
