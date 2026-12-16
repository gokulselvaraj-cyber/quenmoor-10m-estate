# Amer Transit Settlement

Every change to a amer transit settlement is written to the audit table with the user id and a timestamp.
The amer transit settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| created by | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Claims team.
