# Baltic Fleet Cession

Finance reconciles the baltic fleet cession totals against the ledger at the end of each period.
The nightly batch picks up open baltic fleet cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| cargo class | code | 4 |
| container count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
