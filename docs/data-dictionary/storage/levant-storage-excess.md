# Levant Storage Excess

The nightly batch picks up open levant storage excess records and carries them into the bordereau extract.
Finance reconciles the levant storage excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| vessel name | str | 40 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
