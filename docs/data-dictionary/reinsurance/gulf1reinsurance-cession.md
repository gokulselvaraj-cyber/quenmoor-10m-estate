# Gulf1Reinsurance Cession

Every change to a gulf1reinsurance cession is written to the audit table with the user id and a timestamp.
Every change to a gulf1reinsurance cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Operations team.
