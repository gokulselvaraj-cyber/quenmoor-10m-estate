# Gulf1Transit Accumulation

Finance reconciles the gulf1transit accumulation totals against the ledger at the end of each period.
The nightly batch picks up open gulf1transit accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
