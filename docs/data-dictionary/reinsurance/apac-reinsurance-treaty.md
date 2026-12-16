# Apac Reinsurance Treaty

Finance reconciles the apac reinsurance treaty totals against the ledger at the end of each period.
The apac reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| peril code | code | 4 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |
| insured name | str | 60 |

Owner: Reinsurance team.
