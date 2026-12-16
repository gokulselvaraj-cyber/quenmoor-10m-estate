# Iberia1Cargo Port

Every change to a iberia1cargo port is written to the audit table with the user id and a timestamp.
The iberia1cargo port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
