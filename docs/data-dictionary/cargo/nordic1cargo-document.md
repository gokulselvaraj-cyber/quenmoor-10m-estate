# Nordic1Cargo Document

Finance reconciles the nordic1cargo document totals against the ledger at the end of each period.
The nightly batch picks up open nordic1cargo document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Operations team.
