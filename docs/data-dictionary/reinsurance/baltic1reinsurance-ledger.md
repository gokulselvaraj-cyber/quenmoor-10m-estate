# Baltic1Reinsurance Ledger

Finance reconciles the baltic1reinsurance ledger totals against the ledger at the end of each period.
The nightly batch picks up open baltic1reinsurance ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| country code | code | 2 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Finance team.
