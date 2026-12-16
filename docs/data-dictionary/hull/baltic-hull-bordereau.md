# Baltic Hull Bordereau

Every change to a baltic hull bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic hull bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
