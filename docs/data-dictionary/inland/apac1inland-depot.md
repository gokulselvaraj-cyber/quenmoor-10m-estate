# Apac1Inland Depot

Every change to a apac1inland depot is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1inland depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Reinsurance team.
