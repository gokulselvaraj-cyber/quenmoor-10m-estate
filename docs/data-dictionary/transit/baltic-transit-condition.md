# Baltic Transit Condition

Finance reconciles the baltic transit condition totals against the ledger at the end of each period.
The nightly batch picks up open baltic transit condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| container count | int | 5 |

Owner: Finance team.
