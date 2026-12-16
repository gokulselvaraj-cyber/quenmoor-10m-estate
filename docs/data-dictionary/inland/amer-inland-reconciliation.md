# Amer Inland Reconciliation

Every change to a amer inland reconciliation is written to the audit table with the user id and a timestamp.
The amer inland reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
