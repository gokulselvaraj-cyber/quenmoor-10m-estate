# Baltic Broker Inspection

The nightly batch picks up open baltic broker inspection records and carries them into the bordereau extract.
Finance reconciles the baltic broker inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| remarks | str | 120 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Reinsurance team.
