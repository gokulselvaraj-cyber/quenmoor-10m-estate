# Baltic1Reinsurance Endorsement

Finance reconciles the baltic1reinsurance endorsement totals against the ledger at the end of each period.
The baltic1reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| effective date | date | 8 |

Owner: Reinsurance team.
