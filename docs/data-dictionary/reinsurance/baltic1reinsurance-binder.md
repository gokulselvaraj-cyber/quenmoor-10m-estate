# Baltic1Reinsurance Binder

The nightly batch picks up open baltic1reinsurance binder records and carries them into the bordereau extract.
Finance reconciles the baltic1reinsurance binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
