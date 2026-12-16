# Iberia Storage Binder

Every change to a iberia storage binder is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia storage binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| voyage ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Underwriting team.
