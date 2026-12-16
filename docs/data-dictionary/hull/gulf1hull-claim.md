# Gulf1Hull Claim

The gulf1hull claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1hull claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| status code | code | 3 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Operations team.
