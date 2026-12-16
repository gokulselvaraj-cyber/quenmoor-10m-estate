# Apac1Offshore Rate

The nightly batch picks up open apac1offshore rate records and carries them into the bordereau extract.
Finance reconciles the apac1offshore rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Operations team.
