# Amer1Storage Journal

Every change to a amer1storage journal is written to the audit table with the user id and a timestamp.
Every change to a amer1storage journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
