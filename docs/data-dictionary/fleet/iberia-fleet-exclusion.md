# Iberia Fleet Exclusion

The iberia fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia fleet exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Reinsurance team.
