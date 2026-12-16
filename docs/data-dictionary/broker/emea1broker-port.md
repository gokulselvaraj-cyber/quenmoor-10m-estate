# Emea1Broker Port

Every change to a emea1broker port is written to the audit table with the user id and a timestamp.
The emea1broker port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
