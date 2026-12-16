# Gulf1Storage Exposure

Finance reconciles the gulf1storage exposure totals against the ledger at the end of each period.
The nightly batch picks up open gulf1storage exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Finance team.
