# Amer1Cargo Policy

Every change to a amer1cargo policy is written to the audit table with the user id and a timestamp.
The amer1cargo policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| country code | code | 2 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
