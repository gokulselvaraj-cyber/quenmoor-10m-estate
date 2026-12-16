# Gulf1Liability Cession

Finance reconciles the gulf1liability cession totals against the ledger at the end of each period.
The nightly batch picks up open gulf1liability cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
