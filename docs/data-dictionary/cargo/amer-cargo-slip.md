# Amer Cargo Slip

The amer cargo slip is created when the broker binds cover and is closed once the final settlement is posted.
The amer cargo slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Claims team.
