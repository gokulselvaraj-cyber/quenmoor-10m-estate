# Apac1Marine Depot

Finance reconciles the apac1marine depot totals against the ledger at the end of each period.
The apac1marine depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Operations team.
