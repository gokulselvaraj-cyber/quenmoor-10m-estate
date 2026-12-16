# Emea1Marine Excess

The emea1marine excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1marine excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Finance team.
