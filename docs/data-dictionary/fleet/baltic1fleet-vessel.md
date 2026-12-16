# Baltic1Fleet Vessel

The nightly batch picks up open baltic1fleet vessel records and carries them into the bordereau extract.
Every change to a baltic1fleet vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Operations team.
