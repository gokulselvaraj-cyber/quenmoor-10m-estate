# Gulf Inland Treaty

The nightly batch picks up open gulf inland treaty records and carries them into the bordereau extract.
Finance reconciles the gulf inland treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Finance team.
