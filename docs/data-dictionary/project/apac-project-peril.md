# Apac Project Peril

Finance reconciles the apac project peril totals against the ledger at the end of each period.
The apac project peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| created by | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| line count | int | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Operations team.
