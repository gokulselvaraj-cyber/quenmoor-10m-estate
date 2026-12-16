# Levant2Reinsurance Endorsement

The nightly batch picks up open levant2reinsurance endorsement records and carries them into the bordereau extract.
Finance reconciles the levant2reinsurance endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| line count | int | 5 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
