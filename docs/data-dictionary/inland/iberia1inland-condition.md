# Iberia1Inland Condition

The nightly batch picks up open iberia1inland condition records and carries them into the bordereau extract.
Finance reconciles the iberia1inland condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Finance team.
