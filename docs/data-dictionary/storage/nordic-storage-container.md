# Nordic Storage Container

The nightly batch picks up open nordic storage container records and carries them into the bordereau extract.
Finance reconciles the nordic storage container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| status code | code | 3 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Finance team.
