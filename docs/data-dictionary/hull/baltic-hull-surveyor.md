# Baltic Hull Surveyor

Every change to a baltic hull surveyor is written to the audit table with the user id and a timestamp.
The baltic hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |
| insured name | str | 60 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
