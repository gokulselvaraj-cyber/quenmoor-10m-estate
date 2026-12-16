# Emea2Cargo Exposure

Finance reconciles the emea2cargo exposure totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Finance team.
