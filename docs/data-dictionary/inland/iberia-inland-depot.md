# Iberia Inland Depot

Finance reconciles the iberia inland depot totals against the ledger at the end of each period.
The nightly batch picks up open iberia inland depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 10 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
