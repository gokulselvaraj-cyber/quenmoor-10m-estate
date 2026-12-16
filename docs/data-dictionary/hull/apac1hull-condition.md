# Apac1Hull Condition

Finance reconciles the apac1hull condition totals against the ledger at the end of each period.
The nightly batch picks up open apac1hull condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
