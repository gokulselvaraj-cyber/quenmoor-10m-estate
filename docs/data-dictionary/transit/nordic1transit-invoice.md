# Nordic1Transit Invoice

The nightly batch picks up open nordic1transit invoice records and carries them into the bordereau extract.
Finance reconciles the nordic1transit invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| quantity | int | 9 |
| country code | code | 2 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Underwriting team.
