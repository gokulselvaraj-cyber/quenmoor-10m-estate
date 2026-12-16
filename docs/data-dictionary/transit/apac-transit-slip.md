# Apac Transit Slip

The apac transit slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac transit slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
