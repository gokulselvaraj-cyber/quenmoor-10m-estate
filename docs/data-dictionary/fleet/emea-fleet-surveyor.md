# Emea Fleet Surveyor

Every change to a emea fleet surveyor is written to the audit table with the user id and a timestamp.
The emea fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| container count | int | 5 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
