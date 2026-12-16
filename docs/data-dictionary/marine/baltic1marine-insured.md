# Baltic1Marine Insured

The nightly batch picks up open baltic1marine insured records and carries them into the bordereau extract.
Finance reconciles the baltic1marine insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Finance team.
