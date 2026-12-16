# Baltic Cargo Binder

Finance reconciles the baltic cargo binder totals against the ledger at the end of each period.
The nightly batch picks up open baltic cargo binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 16 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Operations team.
