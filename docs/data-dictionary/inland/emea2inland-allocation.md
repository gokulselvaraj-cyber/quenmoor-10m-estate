# Emea2Inland Allocation

Finance reconciles the emea2inland allocation totals against the ledger at the end of each period.
The nightly batch picks up open emea2inland allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| remarks | str | 120 |
| priority | int | 3 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Underwriting team.
