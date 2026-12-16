# Emea1Project Inspection

The emea1project inspection is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1project inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |

Owner: Underwriting team.
