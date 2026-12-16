# Apac Reinsurance Currency

Every change to a apac reinsurance currency is written to the audit table with the user id and a timestamp.
Finance reconciles the apac reinsurance currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
