# Baltic Cargo Allocation

Finance reconciles the baltic cargo allocation totals against the ledger at the end of each period.
The nightly batch picks up open baltic cargo allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| container count | int | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
