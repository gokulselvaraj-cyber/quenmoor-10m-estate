# Levant2Transit Deductible

Every change to a levant2transit deductible is written to the audit table with the user id and a timestamp.
The levant2transit deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
