# Gulf1Project Policy

The gulf1project policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1project policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
