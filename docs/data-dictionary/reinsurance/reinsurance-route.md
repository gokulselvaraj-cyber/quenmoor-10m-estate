# Reinsurance Route

Underwriting authority limits apply to the reinsurance route; amounts above the limit go to a referral queue.
Every change to a reinsurance route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| quantity | int | 9 |
| settlement date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
