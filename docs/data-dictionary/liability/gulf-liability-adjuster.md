# Gulf Liability Adjuster

The gulf liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf liability adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
