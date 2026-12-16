# Apac1Fleet Adjuster

The nightly batch picks up open apac1fleet adjuster records and carries them into the bordereau extract.
The apac1fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| priority | int | 3 |

Owner: Claims team.
