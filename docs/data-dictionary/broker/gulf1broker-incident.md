# Gulf1Broker Incident

The gulf1broker incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1broker incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
