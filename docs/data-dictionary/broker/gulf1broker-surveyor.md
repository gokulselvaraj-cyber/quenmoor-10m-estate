# Gulf1Broker Surveyor

The gulf1broker surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1broker surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Reinsurance team.
