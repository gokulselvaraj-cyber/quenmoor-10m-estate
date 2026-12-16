# Baltic Liability Surveyor

Finance reconciles the baltic liability surveyor totals against the ledger at the end of each period.
The baltic liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Operations team.
