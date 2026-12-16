# Levant Reinsurance Document

Every change to a levant reinsurance document is written to the audit table with the user id and a timestamp.
The levant reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| container count | int | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Reinsurance team.
