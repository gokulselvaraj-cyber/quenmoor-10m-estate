# Amer Fleet Treaty

Every change to a amer fleet treaty is written to the audit table with the user id and a timestamp.
The amer fleet treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
