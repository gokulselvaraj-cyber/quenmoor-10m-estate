# Nordic1Fleet Condition

The nordic1fleet condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1fleet condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Underwriting team.
