# Baltic Broker Claim

Finance reconciles the baltic broker claim totals against the ledger at the end of each period.
The baltic broker claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Underwriting team.
