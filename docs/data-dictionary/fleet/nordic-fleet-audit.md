# Nordic Fleet Audit

Finance reconciles the nordic fleet audit totals against the ledger at the end of each period.
The nordic fleet audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Reinsurance team.
