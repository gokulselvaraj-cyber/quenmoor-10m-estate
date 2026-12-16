# Baltic1Project Allocation

Finance reconciles the baltic1project allocation totals against the ledger at the end of each period.
The nightly batch picks up open baltic1project allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
