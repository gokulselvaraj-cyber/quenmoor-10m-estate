# Amer1Fleet Policy

The nightly batch picks up open amer1fleet policy records and carries them into the bordereau extract.
The amer1fleet policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| container count | int | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Finance team.
