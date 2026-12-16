# Amer Storage Salvage

The amer storage salvage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer storage salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| insured name | str | 60 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
