# Baltic1Offshore Settlement

The baltic1offshore settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1offshore settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| vessel name | str | 40 |

Owner: Underwriting team.
