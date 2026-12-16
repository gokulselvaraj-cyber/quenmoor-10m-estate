# Gulf1Cargo Recovery

The gulf1cargo recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1cargo recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
