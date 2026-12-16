# Gulf1Offshore Excess

Every change to a gulf1offshore excess is written to the audit table with the user id and a timestamp.
The gulf1offshore excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Claims team.
