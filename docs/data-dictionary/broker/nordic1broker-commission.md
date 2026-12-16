# Nordic1Broker Commission

Finance reconciles the nordic1broker commission totals against the ledger at the end of each period.
The nordic1broker commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Reinsurance team.
