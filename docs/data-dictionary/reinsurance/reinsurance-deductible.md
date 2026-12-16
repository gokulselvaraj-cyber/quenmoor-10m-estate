# Reinsurance Deductible

Every change to a reinsurance deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the reinsurance deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
