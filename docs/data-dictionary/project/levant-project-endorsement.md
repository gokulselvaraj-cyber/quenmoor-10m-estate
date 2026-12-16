# Levant Project Endorsement

Every change to a levant project endorsement is written to the audit table with the user id and a timestamp.
The levant project endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
