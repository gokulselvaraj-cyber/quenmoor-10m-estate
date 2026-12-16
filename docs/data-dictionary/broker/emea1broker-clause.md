# Emea1Broker Clause

The emea1broker clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1broker clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Finance team.
