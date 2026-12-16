# Amer1Offshore Exclusion

Finance reconciles the amer1offshore exclusion totals against the ledger at the end of each period.
The amer1offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Underwriting team.
