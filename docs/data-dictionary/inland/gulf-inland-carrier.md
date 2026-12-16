# Gulf Inland Carrier

Finance reconciles the gulf inland carrier totals against the ledger at the end of each period.
The gulf inland carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| created by | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Operations team.
