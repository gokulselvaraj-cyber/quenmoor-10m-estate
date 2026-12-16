# Amer Inland Adjuster

Finance reconciles the amer inland adjuster totals against the ledger at the end of each period.
The amer inland adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| broker ref | str | 14 |
| effective date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
