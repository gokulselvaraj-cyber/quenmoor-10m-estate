# Iberia Reinsurance Binder

Every change to a iberia reinsurance binder is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia reinsurance binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Underwriting team.
