# Baltic Reinsurance Tariff

Finance reconciles the baltic reinsurance tariff totals against the ledger at the end of each period.
Every change to a baltic reinsurance tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| container count | int | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
