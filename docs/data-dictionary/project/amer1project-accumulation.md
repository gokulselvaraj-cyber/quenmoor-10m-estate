# Amer1Project Accumulation

Every change to a amer1project accumulation is written to the audit table with the user id and a timestamp.
The amer1project accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
