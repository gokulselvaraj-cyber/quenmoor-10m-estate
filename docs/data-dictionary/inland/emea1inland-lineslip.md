# Emea1Inland Lineslip

The emea1inland lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1inland lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Finance team.
