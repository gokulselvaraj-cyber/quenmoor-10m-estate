# Baltic Fleet Deductible

Finance reconciles the baltic fleet deductible totals against the ledger at the end of each period.
The nightly batch picks up open baltic fleet deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |

Owner: Underwriting team.
