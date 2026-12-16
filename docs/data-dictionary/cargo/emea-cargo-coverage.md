# Emea Cargo Coverage

Every change to a emea cargo coverage is written to the audit table with the user id and a timestamp.
Every change to a emea cargo coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| line count | int | 5 |
| container count | int | 5 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Reinsurance team.
