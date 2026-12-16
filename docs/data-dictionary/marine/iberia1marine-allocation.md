# Iberia1Marine Allocation

Finance reconciles the iberia1marine allocation totals against the ledger at the end of each period.
The nightly batch picks up open iberia1marine allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Finance team.
