# Iberia1Transit Hold

Finance reconciles the iberia1transit hold totals against the ledger at the end of each period.
The iberia1transit hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
