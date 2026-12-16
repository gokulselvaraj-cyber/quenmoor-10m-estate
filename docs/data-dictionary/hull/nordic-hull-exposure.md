# Nordic Hull Exposure

The nightly batch picks up open nordic hull exposure records and carries them into the bordereau extract.
Finance reconciles the nordic hull exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Operations team.
