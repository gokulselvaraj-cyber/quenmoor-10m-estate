# Reinsurance Reserve

Finance reconciles the reinsurance reserve totals against the ledger at the end of each period.
The reinsurance reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
