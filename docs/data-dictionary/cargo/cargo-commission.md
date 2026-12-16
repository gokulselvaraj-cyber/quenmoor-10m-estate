# Cargo Commission

Every change to a cargo commission is written to the audit table with the user id and a timestamp.
Every change to a cargo commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
