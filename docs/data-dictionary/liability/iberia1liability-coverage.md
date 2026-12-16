# Iberia1Liability Coverage

Finance reconciles the iberia1liability coverage totals against the ledger at the end of each period.
The nightly batch picks up open iberia1liability coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| expiry date | date | 8 |
| peril code | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| created by | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Operations team.
