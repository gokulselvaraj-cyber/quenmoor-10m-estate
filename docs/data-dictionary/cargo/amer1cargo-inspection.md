# Amer1Cargo Inspection

Every change to a amer1cargo inspection is written to the audit table with the user id and a timestamp.
Every change to a amer1cargo inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
