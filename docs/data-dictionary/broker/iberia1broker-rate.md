# Iberia1Broker Rate

The iberia1broker rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1broker rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Reinsurance team.
