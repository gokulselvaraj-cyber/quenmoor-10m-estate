# Inland Carrier

The nightly batch picks up open inland carrier records and carries them into the bordereau extract.
Finance reconciles the inland carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 12 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
