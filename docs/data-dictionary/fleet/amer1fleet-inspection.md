# Amer1Fleet Inspection

The amer1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1fleet inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 10 |
| priority | int | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.
