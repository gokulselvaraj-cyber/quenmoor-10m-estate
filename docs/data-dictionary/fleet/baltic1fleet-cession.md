# Baltic1Fleet Cession

Finance reconciles the baltic1fleet cession totals against the ledger at the end of each period.
The baltic1fleet cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Reinsurance team.
