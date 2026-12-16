# Iberia1Broker Treaty

The iberia1broker treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1broker treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 10 |
| settlement date | date | 8 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| country code | code | 2 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Operations team.
