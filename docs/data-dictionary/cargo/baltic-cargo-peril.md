# Baltic Cargo Peril

The baltic cargo peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic cargo peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
