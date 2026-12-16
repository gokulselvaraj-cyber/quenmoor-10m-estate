# Nordic Storage Quote

Finance reconciles the nordic storage quote totals against the ledger at the end of each period.
The nightly batch picks up open nordic storage quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Reinsurance team.
