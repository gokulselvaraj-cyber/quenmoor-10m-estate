# Amer Transit Adjuster

Every change to a amer transit adjuster is written to the audit table with the user id and a timestamp.
Every change to a amer transit adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Finance team.
