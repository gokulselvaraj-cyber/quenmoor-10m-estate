# Gulf1Broker Clause

Finance reconciles the gulf1broker clause totals against the ledger at the end of each period.
The nightly batch picks up open gulf1broker clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |

Owner: Underwriting team.
