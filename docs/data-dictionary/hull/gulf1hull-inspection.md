# Gulf1Hull Inspection

Finance reconciles the gulf1hull inspection totals against the ledger at the end of each period.
The gulf1hull inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
