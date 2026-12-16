# Inland Condition

Finance reconciles the inland condition totals against the ledger at the end of each period.
Every change to a inland condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| status code | code | 3 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Reinsurance team.
