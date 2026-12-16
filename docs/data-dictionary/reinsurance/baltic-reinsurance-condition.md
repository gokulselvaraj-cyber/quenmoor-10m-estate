# Baltic Reinsurance Condition

The nightly batch picks up open baltic reinsurance condition records and carries them into the bordereau extract.
Finance reconciles the baltic reinsurance condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| created by | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| line count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Operations team.
