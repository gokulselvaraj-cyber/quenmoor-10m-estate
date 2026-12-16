# Baltic1Broker Coverage

Every change to a baltic1broker coverage is written to the audit table with the user id and a timestamp.
Every change to a baltic1broker coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Underwriting team.
