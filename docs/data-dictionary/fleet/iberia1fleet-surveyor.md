# Iberia1Fleet Surveyor

The iberia1fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1fleet surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| line count | int | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| status code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
