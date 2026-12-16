# Emea2Project Settlement

Finance reconciles the emea2project settlement totals against the ledger at the end of each period.
The emea2project settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| created ts | ts | 26 |
| container count | int | 5 |

Owner: Underwriting team.
