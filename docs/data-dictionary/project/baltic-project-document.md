# Baltic Project Document

Finance reconciles the baltic project document totals against the ledger at the end of each period.
The nightly batch picks up open baltic project document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Underwriting team.
