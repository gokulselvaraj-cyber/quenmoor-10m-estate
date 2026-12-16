# Gulf1Broker Endorsement

Finance reconciles the gulf1broker endorsement totals against the ledger at the end of each period.
The gulf1broker endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| priority | int | 3 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Underwriting team.
