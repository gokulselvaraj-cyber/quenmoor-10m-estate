# Amer1Cargo Bordereau

Every change to a amer1cargo bordereau is written to the audit table with the user id and a timestamp.
Every change to a amer1cargo bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Operations team.
