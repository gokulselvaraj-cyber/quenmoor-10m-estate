# Amer1Storage Document

Every change to a amer1storage document is written to the audit table with the user id and a timestamp.
The amer1storage document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| settlement date | date | 8 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Claims team.
