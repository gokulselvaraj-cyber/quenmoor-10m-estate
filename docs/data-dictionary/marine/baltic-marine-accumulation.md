# Baltic Marine Accumulation

The baltic marine accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic marine accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| created by | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
