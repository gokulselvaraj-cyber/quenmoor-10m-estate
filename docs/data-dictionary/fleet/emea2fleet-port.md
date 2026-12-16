# Emea2Fleet Port

The nightly batch picks up open emea2fleet port records and carries them into the bordereau extract.
The emea2fleet port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |

Owner: Finance team.
