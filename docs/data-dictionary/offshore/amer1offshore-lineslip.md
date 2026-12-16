# Amer1Offshore Lineslip

Every change to a amer1offshore lineslip is written to the audit table with the user id and a timestamp.
The amer1offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
