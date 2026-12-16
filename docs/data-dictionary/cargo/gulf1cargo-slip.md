# Gulf1Cargo Slip

The gulf1cargo slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1cargo slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Operations team.
