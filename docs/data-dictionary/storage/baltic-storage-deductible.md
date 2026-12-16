# Baltic Storage Deductible

Every change to a baltic storage deductible is written to the audit table with the user id and a timestamp.
The baltic storage deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Operations team.
