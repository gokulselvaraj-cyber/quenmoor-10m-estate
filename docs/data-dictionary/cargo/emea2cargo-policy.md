# Emea2Cargo Policy

Every change to a emea2cargo policy is written to the audit table with the user id and a timestamp.
Every change to a emea2cargo policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| effective date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| container count | int | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Reinsurance team.
