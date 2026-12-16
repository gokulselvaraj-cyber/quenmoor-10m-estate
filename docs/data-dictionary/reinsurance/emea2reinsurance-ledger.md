# Emea2Reinsurance Ledger

The emea2reinsurance ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2reinsurance ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Finance team.
