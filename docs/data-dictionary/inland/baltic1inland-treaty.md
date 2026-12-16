# Baltic1Inland Treaty

Finance reconciles the baltic1inland treaty totals against the ledger at the end of each period.
The nightly batch picks up open baltic1inland treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| status code | code | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Underwriting team.
