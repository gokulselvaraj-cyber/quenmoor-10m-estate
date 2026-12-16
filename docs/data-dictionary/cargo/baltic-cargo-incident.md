# Baltic Cargo Incident

The baltic cargo incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic cargo incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
