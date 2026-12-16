# Baltic1Transit Inspection

Finance reconciles the baltic1transit inspection totals against the ledger at the end of each period.
The nightly batch picks up open baltic1transit inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| container count | int | 5 |
| peril code | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Claims team.
